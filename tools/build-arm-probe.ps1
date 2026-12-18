param(
    [Parameter(Mandatory = $true)]
    [string]$ArmBin
)

$ErrorActionPreference = 'Stop'
$root = (Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '..')).Path
$output = Join-Path $root 'build\f33-arm'
New-Item -ItemType Directory -Force -Path $output | Out-Null

function Invoke-ArmTool([string]$name, [string[]]$arguments) {
    $program = Join-Path $ArmBin "arm-none-eabi-$name.exe"
    & $program @arguments
    if ($LASTEXITCODE -ne 0) { throw "ARM $name failed ($LASTEXITCODE)" }
}

$flags = @(
    '-std=c++17', '-mthumb', '-mtune=cortex-m33', '-march=armv8-m.main+dsp+fp',
    '-mfpu=fpv5-sp-d16', '-mfloat-abi=hard', '-funsigned-char', '-fshort-enums', '-fshort-wchar',
    '-Os', '-fno-exceptions', '-fno-rtti',
    '-ffunction-sections', '-fdata-sections', '-fstack-usage',
    '-Wall', '-Wextra', '-Wpedantic', '-I', (Join-Path $root 'navigation')
)

Invoke-ArmTool 'g++' @('--version')
$objects = @(
    @{Source = 'navigation\navigation_core.cpp'; Name = 'navigation_core.o'},
    @{Source = 'native\map_projection.cpp'; Name = 'map_projection.o'},
    @{Source = 'tools\arm_core_sizes.cpp'; Name = 'arm_core_sizes.o'}
)
foreach ($entry in $objects) {
    # GCC 14 freestanding libstdc++ does not expose <cmath>.
    $mode = @(if ($entry.Name -ne 'map_projection.o') { '-ffreestanding' })
    Invoke-ArmTool 'g++' ($flags + $mode + @('-c', (Join-Path $root $entry.Source), '-o', (Join-Path $output $entry.Name)))
}

$core = Join-Path $output 'navigation_core.o'
$map = Join-Path $output 'map_projection.o'
$probe = Join-Path $output 'arm_core_sizes.o'
Invoke-ArmTool 'readelf' @('-A', $core)
Invoke-ArmTool 'size' @($core, $map)
Invoke-ArmTool 'nm' @('-S', '--radix=d', '--defined-only', $probe)
Invoke-ArmTool 'nm' @('-u', $core, $map)
foreach ($name in @('navigation_core.su','map_projection.su')) {
    Get-Content -LiteralPath (Join-Path $output $name)
}

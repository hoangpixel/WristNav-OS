param(
    [Parameter(Mandatory = $true)][string]$RegularFont,
    [Parameter(Mandatory = $true)][string]$BoldFont,
    [Parameter(Mandatory = $true)][string]$FontConverter,
    [ValidateSet('eh-lb523_hcpu', 'eh-lb523_dual_hcpu', 'eh-lb551_hcpu')]
    [string]$Board = 'eh-lb523_hcpu',
    [ValidateRange(8, 385)][int]$BufferRows = 40,
    [ValidateRange(1, 64)][int]$Jobs = 8
)

$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
# Retain the previous reference project's output path.
$buildName = if ($Board -eq 'eh-lb551_hcpu') { "f34-rows-$BufferRows" } else { "f41-$Board-rows-$BufferRows" }
$project = Join-Path (Join-Path $root 'build') $buildName
$fonts = Join-Path $project 'fonts'
$null = New-Item -ItemType Directory -Force -Path $fonts
if (-not $env:SIFLI_SDK -or (arm-none-eabi-g++ --version | Select-Object -First 1) -notmatch '14\.2\.1') {
    throw 'Export SiFli SDK v2.5.2 with ARM GCC 14.2.1 first.'
}
$expectedSdk = 'c1c8333150fdf12307fb554be04503fd702d63ff'
$actualSdk = git -C $env:SIFLI_SDK rev-parse HEAD
if ($LASTEXITCODE -ne 0 -or $actualSdk -ne $expectedSdk) { throw 'Unexpected SiFli SDK revision.' }

$RegularFont = (Resolve-Path -LiteralPath $RegularFont).Path
$BoldFont = (Resolve-Path -LiteralPath $BoldFont).Path
$FontConverter = (Resolve-Path -LiteralPath $FontConverter).Path
if ((Get-FileHash $RegularFont).Hash -ne 'b85c38ecea8a7cfb39c24e395a4007474fa5a4fc864f6ee33309eb4948d232d5' -or
    (Get-FileHash $BoldFont).Hash -ne 'c976e4b1b99edc88775377fcc21692ca4bfa46b6d6ca6522bfda505b28ff9d6a') {
    throw 'Unexpected Noto Sans input files.'
}
if ((& $FontConverter --version) -notmatch '\b1\.5\.3\b') { throw 'Expected lv_font_conv 1.5.3.' }

# Printable ASCII, precomposed Vietnamese, combining marks and UI punctuation.
$vietnamese = '0x20-0x7E,0xC0-0xC3,0xC8-0xCA,0xCC-0xCD,0xD2-0xD5,0xD9-0xDA,0xDD,0xE0-0xE3,0xE8-0xEA,0xEC-0xED,0xF2-0xF5,0xF9-0xFA,0xFD,0x102-0x103,0x110-0x111,0x128-0x129,0x168-0x169,0x1A0-0x1A1,0x1AF-0x1B0,0x300-0x303,0x306,0x309,0x31B,0x323,0x1EA0-0x1EF9,0xB7,0xD7,0x2013-0x2014'
function Convert-WatchFont($name, $size, $inputFont, $range) {
    Push-Location $fonts
    try {
        & $FontConverter --size $size --font $inputFont -r $range --bpp 2 --format lvgl --no-compress --no-kerning --lv-font-name $name -o "$name.c"
        if ($LASTEXITCODE) { throw "Font generation failed for $name." }
    } finally {
        Pop-Location
    }
}
Convert-WatchFont wristnav_small 13 $RegularFont $vietnamese
Convert-WatchFont wristnav_body 17 $BoldFont $vietnamese
Convert-WatchFont wristnav_title 23 $BoldFont $vietnamese
Convert-WatchFont wristnav_large 43 $BoldFont '0x20,0x2C,0x30-0x3A,0x6B,0x6D'

Copy-Item (Join-Path $root 'embedded/project/*') $project -Force
$oldRoot = $env:WRISTNAV_PROJECT_ROOT
$oldRows = $env:WRISTNAV_BUFFER_ROWS
try {
    $env:WRISTNAV_PROJECT_ROOT = $root
    $env:WRISTNAV_BUFFER_ROWS = $BufferRows.ToString()
    Push-Location $project
    try {
        scons "--board=$Board" "-j$Jobs"
        if ($LASTEXITCODE) { throw "WristNav reference build failed for $Board." }
    } finally {
        Pop-Location
    }
} finally {
    $env:WRISTNAV_PROJECT_ROOT = $oldRoot
    $env:WRISTNAV_BUFFER_ROWS = $oldRows
}

"""Independent bit-level audit for W0.6 indexed frames, without the W0.5 decoder."""
import struct
import zlib


def require(ok, message):
    if not ok:
        raise ValueError(message)


class Reader:
    def __init__(self, data):
        self.data = data
        self.pos = 0

    def take(self, width):
        byte, shift = divmod(self.pos, 8)
        self.pos += width
        require(self.pos <= len(self.data)*8, "short bitstream")
        return int.from_bytes(self.data[byte:byte+3], "little") >> shift & ((1 << width)-1)

    def finish(self):
        require(int.from_bytes(self.data, "little") >> self.pos == 0, "nonzero padding")
        return len(self.data)*8 - self.pos


def alphabet(lengths):
    codes = {}
    value = 0
    for width in range(1, max(lengths)+1):
        value <<= 1
        for symbol, size in enumerate(lengths):
            if size == width:
                require(value < 1 << width, "invalid tree")
                codes[width, value] = symbol
                value += 1

    def read(bits):
        prefix = 0
        for n in range(1, 16):
            prefix = (prefix << 1) | bits.take(1)
            if (n, prefix) in codes:
                return codes[n, prefix]
        raise ValueError("bad prefix")
    return read


def trees(bits):
    nl, nd, nc = bits.take(5)+257, bits.take(5)+1, bits.take(4)+4
    require(nl <= 286 and nd <= 30, "alphabet size")
    order = [16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15]
    sizes = [0]*19
    for i in order[:nc]:
        sizes[i] = bits.take(3)
    read = alphabet(sizes)
    lengths = []
    while len(lengths) < nl+nd:
        s = read(bits)
        if s < 16:
            lengths.append(s)
        elif s == 16:
            require(lengths, "missing previous length")
            lengths.extend([lengths[-1]]*(3+bits.take(2)))
        else:
            lengths.extend([0]*((3+bits.take(3)) if s == 17 else (11+bits.take(7))))
    require(len(lengths) == nl+nd and lengths[256], "bad lengths")
    return alphabet(lengths[:nl]), alphabet(lengths[nl:])


def block(bits, lit, dist, expected):
    size = 0
    while True:
        s = lit(bits)
        if s == 256:
            require(size == expected, "wrong expanded size")
            return
        if s < 256:
            size += 1
        else:
            n = max(0, (s-261)//4)
            previous = size
            size += 258 if s == 285 else (
                s-254 if s <= 264 else 3 + ((4+(s-265)%4) << n) + bits.take(n))
            d = dist(bits)
            k = d//2-1
            back = d+1 if d < 4 else 1 + ((2+d%2) << k) + bits.take(k)
            require(back <= previous, "distance")
        require(size <= expected, "expansion limit")


def audit(frame, *, probe_tail=False):
    require(32 <= len(frame) <= 65536 and len(frame)%4 == 0, "bounds")
    length, tag, w, h, colors, ext = struct.unpack_from(">I4s4H", frame, 8)
    require(tag == bytes.fromhex("43082000") and 1 <= w <= 320 and 1 <= h <= 385, "header")
    require(struct.unpack_from("<II", frame) == (w*h, 0), "size")
    require((1 <= colors <= 255 and ext == 0) or (colors, ext) == (0, 256), "colors")
    palette = [bytes((r, g, b, a)) for b, g, r, a in
               struct.iter_unpack("4B", frame[24:24+4*(colors+ext)])]
    p = 24+4*(colors+ext)
    end = 8+length
    require(p+12 <= end <= len(frame) and len(frame)-end < 4 and not any(frame[end:]), "end")
    rows, count = struct.unpack_from(">HH", frame, p)
    require((rows, count) == (h, 1) or
            ((rows, count) == (128, 2) and 128 < h <= 256), "rows")
    start = p+4+4*count
    offsets = [8+x for x in struct.unpack_from(f">{count}I", frame, p+4)] + [end]
    require(0 < offsets[0]-start <= 512 and all(
        a%4 == 0 and a < b for a, b in zip(offsets, offsets[1:])), "offsets")
    header = Reader(frame[start:offsets[0]])
    lit, dist = trees(header)
    require(header.finish() < 32, "tree padding")
    tree = int.from_bytes(header.data, "little")
    # Reassemble a continuous, unaligned raw stream, keeping original BFINAL bits.
    stream = total = 0
    padding = []
    for i, (a, b) in enumerate(zip(offsets, offsets[1:])):
        # Optional upstream diagnostic only. Negative padding reports missing bits.
        extra = 1 if probe_tail and count == 1 else 0
        bits = Reader(frame[a:b] + bytes(extra))
        control = bits.take(3)
        require(control == 4 + (b == end), "control")
        block(bits, lit, dist, (w+1)*min(rows, h-i*rows))
        pad = bits.finish()-8*extra
        require(pad < (8 if count == 2 and b == end else 32), "excess padding")
        padding.append(pad)
        payload = int.from_bytes(bits.data, "little") >> 3
        stream |= (control | tree << 3 | payload << (3+header.pos)) << total
        total += bits.pos+header.pos
    z = zlib.decompressobj(-15)
    limit = (w+1)*h
    raw = z.decompress(stream.to_bytes((total+7)//8, "little"), limit+1)
    require(z.eof and len(raw) == limit and not z.unused_data and not z.unconsumed_tail, "inflate")
    require(not any(raw[::w+1]), "filter")
    indices = bytearray(raw)
    del indices[::w+1]
    require(max(indices) < len(palette), "index")
    return (w, h, header.pos, tuple(padding)), b"".join(palette[i] for i in indices)

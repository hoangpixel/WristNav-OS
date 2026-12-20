"""WristNav W0.6. Encode an isolated indexed image in memory, never a package."""
from bisect import bisect_right
from collections import Counter
from struct import pack


class Writer:
    def __init__(self):
        self.data = bytearray()
        self.pending = self.bits = 0

    def put(self, value, width):
        if not 0 <= value < 1 << width:
            raise ValueError("bit field overflow")
        self.pending |= value << self.bits
        self.bits += width
        while self.bits >= 8:
            self.data.append(self.pending & 255)
            self.bits -= 8
            self.pending >>= 8

    def finish(self):
        return bytes(self.data) + (bytes([self.pending]) if self.bits else b"")


def aligned(data):
    return data + bytes(-len(data) % 4)


def codes(freq):
    """Complete balanced Huffman tree. Award shorter codes by frequency."""
    symbols = sorted(freq, key=lambda s: (-freq[s], s))
    if len(symbols) == 1:
        symbols.append(int(symbols[0] == 0))
    width = (len(symbols)-1).bit_length()
    short = (1 << width)-len(symbols)
    lengths = [0]*(max(symbols)+1)
    for index, s in enumerate(symbols):
        lengths[s] = width - (index < short)
    table = {}
    code = last = 0
    for s in sorted(symbols, key=lambda s: (lengths[s], s)):
        n = lengths[s]
        code <<= n-last
        # RFC 1951 sends canonical codes most significant bit first.
        table[s] = int(f"{code:0{n}b}"[::-1], 2), n
        code += 1
        last = n
    return lengths, table


def dynamic(literals, distances):
    ll, lit = codes(literals)
    dl, dist = codes(distances or Counter({0: 1}))
    # Encode code lengths directly. No repeat operators are needed.
    cl, alphabet = codes(Counter(ll+dl))
    cl += [0]*(19-len(cl))
    out = Writer()
    out.put(len(ll)-257, 5)
    out.put(len(dl)-1, 5)
    out.put(15, 4)
    for s in (16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15):
        out.put(cl[s], 3)
    for n in ll+dl:
        out.put(*alphabet[n])
    return aligned(out.finish()), lit, dist


LENGTH = (3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31,
          35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258)
DISTANCE = (1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257,
            385, 513, 769, 1025, 1537, 2049)


def tokens(raw, stride):
    # Runs and row matches at power-of-two intervals. History resets per strip.
    candidates = (1, stride, 2*stride, 4*stride, 8*stride)
    i = 0
    while i < len(raw):
        length = 2
        for back in candidates:
            if i < back or length == 258:
                break
            n = 0
            while n < 258 and i+n < len(raw) and raw[i+n] == raw[i+n-back]:
                n += 1
            if n > length:
                length, distance = n, back
        if length < 3:
            yield raw[i], 0, 0, 0
            i += 1
        else:
            lcode = bisect_right(LENGTH, length)-1
            d = bisect_right(DISTANCE, distance)-1
            yield 257+lcode, length-LENGTH[lcode], d, distance-DISTANCE[d]
            i += length
    yield 256, 0, 0, 0


def encode(w, h, rgba, *, split=False):
    """Straight RGBA8888, at most 256 exact colors. No implicit quantization."""
    if (type(w) is not int or type(h) is not int or not 1 <= w <= 320 or
            not 1 <= h <= 385 or not isinstance(rgba, bytes) or len(rgba) != 4*w*h):
        raise ValueError("invalid image")
    if type(split) is not bool or (split and not 128 < h <= 256):
        raise ValueError("unsupported strip layout")
    rows = 128 if split else h
    palette = {}
    raw = bytearray()
    for i in range(0, len(rgba), 4):
        if i % (4*w) == 0:
            raw.append(0)
        pixel = rgba[i:i+4]
        index = palette.setdefault(pixel, len(palette))
        if index >= 256:
            raise ValueError("more than 256 colors")
        raw.append(index)

    stride = w+1
    step = rows*stride
    strips = [raw[i:i+step] for i in range(0, len(raw), step)]
    literals, distances = Counter(), Counter()
    for part in strips:
        for s, _, d, _ in tokens(part, stride):
            literals[s] += 1
            if s > 256:
                distances[d] += 1
    header, lit, dist = dynamic(literals, distances)
    count = len(palette)
    fields = (0, 256) if count == 256 else (count, 0)
    metadata = pack(">4s4H", bytes.fromhex("43082000"), w, h, *fields)
    metadata += b"".join(bytes((b, g, r, a)) for r, g, b, a in palette)
    metadata += pack(">HH", rows, len(strips))
    base = 4+len(metadata)+4*len(strips)
    offsets = []
    body = header
    for i, part in enumerate(strips):
        offsets.append(base+len(body))
        final = i == len(strips)-1
        out = Writer()
        out.put(4+final, 3)
        for s, extra, d, offset in tokens(part, stride):
            out.put(*lit[s])
            if s > 256:
                out.put(extra, 0 if s == 285 else max(0, (s-261)//4))
                out.put(*dist[d])
                out.put(offset, max(0, d//2-1))
        chunk = out.finish()
        body += chunk if split and final else aligned(chunk)
    if 8+base+len(body) > 65536:
        raise ValueError("frame exceeds W0.5 limit")
    return (pack("<II", w*h, 0) + pack(">I", base+len(body)) + metadata +
            pack(f">{len(offsets)}I", *offsets) + aligned(body))

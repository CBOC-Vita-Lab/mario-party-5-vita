"""Apply reviewed PAL asset indices to the USA-native archive layout."""
import hashlib
import json
import struct
import zlib
from pathlib import Path

from merge_archive import pack_archive, unpack_archive


def zlib_entry(entry):
    size, kind, inner_size, compressed = struct.unpack_from('>4I', entry)
    if kind != 7 or size != inner_size or compressed > len(entry) - 16:
        raise ValueError('title: unexpected asset compression')
    raw = zlib.decompress(entry[16:16 + compressed])
    if len(raw) != size or not raw.startswith(b'HSF'):
        raise ValueError('title: invalid model')
    return raw


def title_texture(entry, european):
    # Both first bitmaps are 184x48 RGBA8. Use the French title texture on the
    # USA mesh and keep the animation and the single existing menu item.
    def texture(raw):
        section, count = struct.unpack_from('>II', raw, 80)
        if not 2 <= count <= 5 or section + count * 32 > len(raw):
            raise ValueError('title: invalid bitmap section')
        first, second = (struct.unpack_from('>I', raw, section + i * 32 + 28)[0] for i in range(2))
        start = section + count * 32 + first
        end = section + count * 32 + second
        if raw[section + 8:section + 14] != bytes.fromhex('062000b80030') or end - start != 184 * 48 * 4 or end > len(raw):
            raise ValueError('title: unexpected start texture layout')
        return start, end

    dest, source = map(zlib_entry, (entry, european))
    a, b = texture(dest)
    start, end = texture(source)
    dest = dest[:a] + source[start:end] + dest[b:]
    data = zlib.compress(dest, 9)
    result = struct.pack('>4I', len(dest), 7, len(dest), len(data)) + data
    return result + b'\0' * (len(result) % 2)


def build(usa, europe, destination):
    review = json.loads(Path(__file__).with_name('reviewed_graphics.json').read_text())
    for archive, spec in review.items():
        name = f'{archive}.bin'
        paths = (usa / name, europe / name)
        if [hashlib.sha256(p.read_bytes()).hexdigest() for p in paths] != spec['sha256']:
            raise ValueError(f'{name}: resource hashes do not match the reviewed layout')
        us, eu = map(unpack_archive, paths)
        for left, right in spec['entries']:
            us[left] = eu[right]
        us.extend(eu[i] for i in spec.get('append', []))
        if archive == 'title':
            us[7] = title_texture(us[7], eu[6])
        output = destination / name
        output.write_bytes(pack_archive(us))
        if unpack_archive(output) != us:
            raise ValueError(f'{name}: archive round-trip failed')
        print(f'{name}: reviewed French assets installed')

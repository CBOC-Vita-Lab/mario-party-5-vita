#!/usr/bin/env python3
"""Prepare the Vita French overlay from GP5E01 and GP5P01 revision 0."""
import argparse
import hashlib
import json
import re
import subprocess
import sys
import tempfile
from pathlib import Path

import prepare_extra_graphics
import prepare_gamemes
import prepare_menu_graphics
import prepare_mode_graphics
from extract_font_widths import EU_DOL_SHA256, WIDTH_COUNT, WIDTH_OFFSET
from merge_archive import pack_archive, unpack_archive
from prepare_messages import read_archive

HERE = Path(__file__).resolve().parent
FILES = tuple(re.findall(r'MP5_FRENCH_ASSET\("([^"]+)"\)',
                         (HERE / '../../vita/src/vita_french_assets.inc').read_text()))
SPECIAL = {
    'board': ('board_fr', (
        '8be9d4b3dcc29c17c050beb58aa8718f38f0c4ba42a423f6d5c8d55c41a483f7',
        '1d643ed9ab88494c0a37afe596db80282e0cef589b34638a8d4ffea669ec64a1',
        '2b6d3799df3e548cafd2a1a9263f3e7a6aea1baba516ceaf59f9932ab4057c70')),
    'card': ('card_FR', (
        '3e7c4b6a41ac2c3f5119f663231435b499ac6ff651bc5b8c0ae70ce512164164',
        'cdf5eca81482f939718ad26164a8788ec88c06d560272a041f08472f6929d61b',
        '045132dd7e2a95df758083525933989dd7cfa77ced024ff6487f943607344322')),
    'result': ('result_fr', (
        'd031e42811c7a27de7edf2e3f5ea37f9ee090a7071ede295928af17ac8762b81',
        '33f26e90d4ca76449254eb90b9bc72c0c63a33ab1041d84831ccf4d36e6bd551',
        '7ca363402226a301573ec8cd2b06c2e55c28b7ee604ef917c43271825d89675a')),
    'w20': ('w20_fr', (
        '87fd2ddcee2e6025a8433ee599b26ba0e701f23467de2a7ac2b04a5264ff972e',
        'bd9e4d48cf7ac49845fb5fa1b3f2064198a4bbbf2ba42c146b6c21a120b546a4',
        '8ff0104632165adde27427c546760fbe269647a360944964a711f67d4f307b30')),
}


def sha(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def run(*command):
    result = subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, check=False)
    if result.returncode:
        raise ValueError(f'{Path(command[0]).name}: {result.stdout.decode(errors="replace").strip()}')
    return result.stdout


def disc_files(source, game_id, tool, destination, paths):
    if source.is_dir():
        boot = (source / 'sys/boot.bin').read_bytes()
        if boot[:8] != game_id.encode() + b'\0\0' or boot[28:32] != b'\xc2\x33\x9f\x3d':
            raise ValueError(f'{source}: expected {game_id} revision 0')
        return source
    header = json.loads(run(tool, 'header', '-j', '-i', source))
    if (header.get('game_id'), header.get('revision')) != (game_id, 0):
        raise ValueError(f'{source}: expected {game_id} revision 0, found {header}')
    if paths:
        for path in paths:
            run(tool, 'extract', '-q', '-i', source, '-o', destination, '-s', path)
    else:
        # DolphinTool extracts sys/main.dol only as part of a whole-disc extraction.
        run(tool, 'extract', '-q', '-i', source, '-o', destination)
    return destination


def write_archive(path, entries):
    path.write_bytes(pack_archive(entries))
    if unpack_archive(path) != entries:
        raise ValueError(f'{path}: archive round-trip failed')


def special_graphics(usa, europe, output):
    for archive, (localized, fingerprints) in SPECIAL.items():
        filename = f'{archive}.bin'
        paths = (usa / filename, europe / filename, europe / f'{localized}.bin')
        if tuple(map(sha, paths)) != fingerprints:
            raise ValueError(f'{archive}: resource hashes do not match the reviewed layout')
        us, en, fr = map(unpack_archive, paths)
        if archive == 'board':
            # Europe has two Mini Bowser variants and two grammatical forms of LAST.
            mapping = {110: 110, 111: 111, 112: 111, 113: 111, 114: 112, 147: 146}
            for i, (english, french) in enumerate(zip(en, fr)):
                if i not in range(110, 114) and i != 146 and english != french:
                    mapping[i + (i >= 114)] = i
            for us_index, fr_index in mapping.items():
                us[us_index] = fr[fr_index]
            us.append(fr[113])
        elif archive == 'result':
            # French has the same slots as USA, including the model entries at 84 and 85.
            us = fr
        else:
            us = [f if e != f else u for u, e, f in zip(us, en, fr, strict=True)]
        write_archive(output / filename, us)


def build(usa, europe, stage):
    us, eu = usa / 'files', europe / 'files'
    message = stage / FILES[0]
    print(run(sys.executable, HERE / 'prepare_messages.py', us / FILES[0], eu / FILES[0],
              eu / 'mess/messdata_fra.bin', message, '--mapping', HERE / 'reviewed_gp5e_gp5p.json').decode().strip())
    us, eu = us / 'data', eu / 'data'
    prepare_mode_graphics.build(us, eu, stage / 'data')
    prepare_extra_graphics.build(us, eu, stage / 'extra')
    for archive in (stage / 'extra').iterdir():
        archive.rename(stage / 'data' / archive.name)
    (stage / 'extra').rmdir()
    prepare_gamemes.build(us / 'gamemes.bin', eu / 'gamemes.bin', stage / 'data/gamemes.bin')
    special_graphics(us, eu, stage / 'data')
    prepare_menu_graphics.build(us, eu, stage / 'data')

    win = unpack_archive(us / 'win.bin')
    french_win = unpack_archive(eu / 'win.bin')
    if len(win) != 46 or len(french_win) != len(win) or win[1:] != french_win[1:]:
        raise ValueError('win.bin: unexpected French font archive layout')
    win[0] = french_win[0]
    write_archive(stage / 'data/win.bin', win)
    dol = europe / 'sys/main.dol'
    if sha(dol) != EU_DOL_SHA256:
        raise ValueError('unsupported European main.dol (SHA-256 mismatch)')
    with dol.open('rb') as stream:
        stream.seek(WIDTH_OFFSET)
        widths = stream.read(WIDTH_COUNT)
    if len(widths) != WIDTH_COUNT or max(widths) > 80:
        raise ValueError('invalid European font widths')
    (stage / 'fontwidth.bin').write_bytes(widths)

    banks = read_archive(message)
    print(f'Validated {len(banks)} French message banks')
    listing = 'MP5-FR-1\n' + ''.join(f'{name} {(stage / name).stat().st_size}\n' for name in FILES)
    (stage / 'files.txt').write_bytes(listing.encode('ascii'))
    manifest = {name: sha(stage / name) for name in (*FILES, 'files.txt', 'fontwidth.bin')}
    (stage / 'sha256.json').write_bytes((json.dumps(manifest, sort_keys=True, indent=2) + '\n').encode())
    return manifest


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('usa', type=Path, help='USA disc image or extracted folder')
    parser.add_argument('europe', type=Path, help='European disc image or extracted folder')
    parser.add_argument('output', type=Path, help='destination for the fr folder')
    parser.add_argument('--dolphin-tool', default='DolphinTool', help='DolphinTool executable (for disc images)')
    args = parser.parse_args()
    try:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        with tempfile.TemporaryDirectory(prefix='mp5-french-', dir=args.output.parent) as temp:
            root = Path(temp)
            u = disc_files(args.usa, 'GP5E01', args.dolphin_tool, root / 'usa', FILES)
            e = disc_files(args.europe, 'GP5P01', args.dolphin_tool, root / 'europe', None)
            stage = root / 'fr'
            stage.mkdir()
            hashes = build(u, e, stage)
            if args.output.exists():
                if any(not (args.output / name).is_file() or sha(args.output / name) != digest
                       for name, digest in {**hashes, 'sha256.json': sha(stage / 'sha256.json')}.items()):
                    raise ValueError(f'{args.output} already exists with different data. Choose a new output directory.')
                print(f'Existing French files verified at {args.output}')
            else:
                stage.rename(args.output)
                print(f'French files prepared at {args.output}')
    except (OSError, ValueError) as error:
        parser.exit(1, f'French preparation failed: {error}\n')


if __name__ == '__main__':
    main()

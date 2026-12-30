"""Create an isolated build tree. No network access or game installation required."""
import argparse
import hashlib
from pathlib import Path
import shutil
import subprocess
import zipfile

ROOT = Path(__file__).resolve().parent
UPSTREAM_SHA256 = 'd3eecb0d957e95cc236952722909891db47bbb692b3fee11d9252256f2c8e8d9'
PREFIX = 'Kerosene-0.11.1-alpha/'


def prepare_continuity_test(source, out):
    # Run the actual pose and handover code with simulated rig buffers.
    body = (source / 'src' / 'bodyshape.cpp').read_text(encoding='utf-8')

    def block(begin, last, end='\n}'):
        start = body.index(begin)
        finish = body.index(end, body.index(last, start)) + len(end)
        return body[start:finish] + '\n'

    poses = (block('bool peek(', 'template <class T> bool rd(', '\n')
             + block('struct Skel {', 'struct Skel {', '\n};')
             + block('int slotOf(', 'int parentOf(')
             + body[body.index('photoClock::Reader stillClock;'):body.index('bool lensRig(')]
             + block('// Bits 0,1', 'void lensPose('))
    (out / 'actual-poses.inc').write_text(poses, encoding='utf-8')
    (out / 'actual-read.inc').write_text(block('bool lensRig(', 'bool readLocalLens('), encoding='utf-8')
    (out / 'known.inc').write_text(block('bool known29(', 'bool known29('), encoding='utf-8')


def stage(archive, out):
    if hashlib.sha256(archive.read_bytes()).hexdigest() != UPSTREAM_SHA256:
        raise SystemExit('Expected the unmodified GitHub source ZIP for Kerosene v0.11.1-alpha. See BUILD.md.')
    if out.exists():
        raise SystemExit('Choose a new, empty build path with --out. Existing directories are never overwritten.')
    out.mkdir(parents=True)
    source = out / 'source'
    with zipfile.ZipFile(archive) as z:
        for item in z.infolist():
            rel = item.filename.removeprefix(PREFIX)
            if item.is_dir() or not rel.startswith(('src/', 'include/', 'sdk/vicehook/')):
                continue
            dest = (source / rel).resolve()
            if not dest.is_relative_to(source):
                raise SystemExit('Invalid source path')
            dest.parent.mkdir(parents=True, exist_ok=True)
            dest.write_bytes(z.read(item).replace(b'\r\n', b'\n'))
    patch = ROOT / 'patches' / 'kerosene.patch'
    # The build tree may be inside another Git checkout. Work in an isolated index.
    subprocess.run(['git', 'init', '--quiet'], cwd=source, check=True)
    cmd = ['git', '-c', 'core.autocrlf=false', 'apply', '--whitespace=nowarn']
    subprocess.run(cmd + ['--check', str(patch)], cwd=source, check=True)
    subprocess.run(cmd + [str(patch)], cwd=source, check=True)
    for p in sorted((ROOT / 'src').iterdir()):
        if p.suffix not in {'.inc', '.h'}:
            continue
        dest = source / 'src' / p.name
        if dest.exists():
            raise SystemExit('Unexpected file conflict in the upstream tree')
        shutil.copyfile(p, dest)
    for rel in ('bridge/photo.cpp', 'bridge/tests.cpp', 'bridge/sdk/vise.h'):
        dest = source / rel
        dest.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(ROOT / rel, dest)
    prepare_continuity_test(source, out)
    for test in ('menu-test.cpp', 'reach-test.cpp', 'motion-test.cpp', 'continuity-test.cpp'):
        shutil.copyfile(ROOT / 'tests' / test, out / test)
    shutil.copyfile(ROOT / 'tools' / 'compile.cmd', out / 'compile.cmd')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('archive', type=Path, help='Kerosene v0.11.1-alpha source ZIP')
    parser.add_argument('--out', type=Path, default=ROOT / 'build')
    args = parser.parse_args()
    out = args.out.resolve()
    stage(args.archive.resolve(), out)
    subprocess.run(['cmd.exe', '/d', '/c', 'compile.cmd'], cwd=out, check=True)
    for name in ('Kerosene.asi', 'ShadesUpPhoto.asi'):
        plugin = out / 'source' / 'build' / name
        print('Built', plugin.relative_to(out), hashlib.sha256(plugin.read_bytes()).hexdigest(), flush=True)


if __name__ == '__main__':
    main()


"""Compile the bilingual file manager and test it on a fresh Kerosene fixture."""
import argparse
from hashlib import sha256
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED

ROOT = Path(__file__).resolve().parent
VERSION = '0.1.0-beta.5'
BETA1_SHA = '6262b01ccfdad0fe6b3dcb415ea43855d08e46db13a90dbad5f53d03115a7f3d'
BETA2_SHA = 'f0e9109ceffe0dedf65a867ddaad2a1bbdc4fc542ece7d1664c651ff58834dcc'
BETA3_SHA = '132976a194109dd48c82695359973fc75be1cc6a988d707a6c2cb347620ea46e'
BETA4_SHA = '9979edef8ded0bd2b54a31a143f41fa6501d36ab57ef351c2d0e32d68663f6a5'
VISE_SHA = '332fa77015bf4265c0bed805743c5cc403760ab1f9b37d01b5d8a366fb8755df'
NAME = 'Shades-Up-' + VERSION + '-Windows-PC'
LARP_SHA = '8e30717aecf466633bc9ca058170e75a6cb30553d0585643ba00c863b0623d9c'
NOTICES = ('Kerosene-LICENSE.txt', 'Kerosene-Credits.md', 'SDL3-LICENSE.txt',
           'THIRD-PARTY.txt', 'ViceHook-LICENSE.txt', 'ViceHook-NOTICE.md', 'VISE.txt')
DOCS = ('README.md', 'README.zh-CN.md', 'CREDITS.md', 'LICENSE', 'CHANGELOG.md',
        'START HERE.txt', 'SHA256SUMS.txt')


def digest(p):
    return sha256(p.read_bytes()).hexdigest()


def csc():
    where = Path(os.environ['ProgramFiles(x86)']) / 'Microsoft Visual Studio/Installer/vswhere.exe'
    text = subprocess.check_output([where, '-latest', '-products', '*', '-requires',
                                    'Microsoft.Component.MSBuild', '-property', 'installationPath', '-utf8'])
    compiler = Path(text.decode('utf-8-sig').strip()) / 'MSBuild/Current/Bin/Roslyn/csc.exe'
    if not compiler.is_file():
        raise SystemExit('Roslyn for .NET Framework was not found. Install VS 2022 Build Tools with MSBuild.')
    return compiler


def compile_and_check(larp, plugin, stage, beta1=None, beta2=None, beta3=None, beta4=None, vise=None):
    if digest(larp) != LARP_SHA:
        raise SystemExit('The installer tests require the original Kerosene-0.11.1-alpha-larp.zip.')
    if b'KEROSENE-VERSION:0.11.1-alpha+ShadesUp.' + VERSION.encode() + b':' not in plugin.read_bytes():
        raise SystemExit('Wrong plugin version. Run build.py first.')
    photo = plugin.with_name('ShadesUpPhoto.asi')
    if b'Shades Up Photo ' + VERSION.encode() + b' ready.' not in photo.read_bytes():
        raise SystemExit('Wrong Photo Mode plugin. Run build.py first.')
    temp = Path(tempfile.mkdtemp(prefix='validation-', dir=stage))
    generated = temp / 'Release.cs'
    generated.write_text('namespace ShadesUp { static class Release { '
                         'internal const string Version = "' + VERSION + '"; '
                         'internal const string PhotoHash = "' + digest(photo) + '"; '
                         'internal const string PluginHash = "' + digest(plugin) + '"; } }\n', encoding='ascii')
    cmd = [csc(), '/nologo', '/noconfig', '/deterministic+', '/optimize+', '/platform:x64',
           '/debug-', '/codepage:65001', '/warnaserror+', '/r:System.dll', '/r:System.Core.dll',
           '/r:System.Windows.Forms.dll', '/r:System.Drawing.dll',
           ROOT / 'installer/Files.cs', ROOT / 'installer/Window.cs', generated]
    exe = temp / 'ShadesUp.exe'
    tests = temp / 'InstallerTests.exe'
    subprocess.run(cmd + ['/target:winexe', '/out:' + str(exe)], cwd=temp, check=True)
    subprocess.run(cmd + ['/target:exe', '/main:ShadesUp.InstallerTests', '/out:' + str(tests),
                          ROOT / 'tests/InstallerTests.cs'], cwd=temp, check=True)
    fixture = temp / 'fixture'
    (fixture / 'payload').mkdir(parents=True)
    (fixture / '.test-only').touch()
    shutil.copyfile(plugin, fixture / 'payload/Kerosene.asi')
    shutil.copyfile(photo, fixture / 'payload/ShadesUpPhoto.asi')
    with ZipFile(larp) as archive:
        for rel in ('mods/Kerosene.asi', 'mods/ViceHook.dll', 'mods/Kerosene/banner.png',
                    'mods/Kerosene/locations.txt'):
            file = fixture / '中文 test (PC)' / rel
            file.parent.mkdir(parents=True, exist_ok=True)
            file.write_bytes(archive.read(rel))
        for file in NOTICES:
            if file not in ('Kerosene-Credits.md', 'VISE.txt') and archive.read('licenses/'+file) != (ROOT/'licenses'/file).read_bytes():
                raise SystemExit('Upstream notice has changed. Check ' + file)
    if vise:
        if digest(vise) != VISE_SHA:
            raise SystemExit('Expected the VISE Runner Bundle 1.1.0 Windows x64 ZIP.')
        native = fixture / 'Darner' / 'native'
        plugins = native / 'plugins'
        plugins.mkdir(parents=True)
        mods = fixture / '中文 test (PC)' / 'mods'
        shutil.copyfile(mods / 'Kerosene.asi', plugins / 'Kerosene.asi')
        shutil.copytree(mods / 'Kerosene', plugins / 'Kerosene')
        with ZipFile(vise) as archive:
            for name in ('ViceHook.dll', 'vise_core.dll', 'xinput1_4.dll'):
                (native / name).write_bytes(archive.read('VISE-Runner-Bundle-1.1.0-windows-x64/' + name))
    for version, previous, expected in ((1, beta1, BETA1_SHA), (2, beta2, BETA2_SHA),
                                        (3, beta3, BETA3_SHA), (4, beta4, BETA4_SHA)):
        if previous is None:
            continue
        if digest(previous) != expected:
            raise SystemExit(f'Upgrade tests require the original Beta {version} Windows PC ZIP.')
        folder = fixture / f'beta{version}'
        folder.mkdir()
        with ZipFile(previous) as archive:
            for name in ('Kerosene.asi', 'ShadesUpPhoto.asi'):
                (folder / name).write_bytes(
                    archive.read(f'Shades-Up-0.1.0-beta.{version}-Windows-PC/payload/' + name))
    subprocess.run([tests], cwd=temp, check=True)
    print('Validation files under build directory', temp.name)
    return exe


def bundle(exe, plugin, dest):
    items = {'ShadesUp.exe': exe.read_bytes(), 'payload/Kerosene.asi': plugin.read_bytes()}
    items['payload/ShadesUpPhoto.asi'] = plugin.with_name('ShadesUpPhoto.asi').read_bytes()
    for path in DOCS[:-1]:
        items[path] = (ROOT / path).read_bytes().replace(b'\r\n', b'\n')
    for path in ('docs/jason-shades-up.png', 'docs/installer-en.png', 'docs/installer-zh.png', 'docs/Guide.md', 'docs/Guide.zh-CN.md'):
        items[path] = (ROOT/path).read_bytes()
    for path in NOTICES:
        items['licenses/'+path] = (ROOT/'licenses'/path).read_bytes()
    items['SHA256SUMS.txt'] = ''.join(sha256(data).hexdigest()+'  '+path+'\n'
                                      for path,data in sorted(items.items())).encode()
    dest.mkdir(parents=True, exist_ok=True)
    zipfile = dest / (NAME + '.zip')
    if zipfile.exists() or (dest / 'SHA256SUMS.txt').exists():
        raise SystemExit('Choose a new output directory to avoid overwriting an existing release.')
    with ZipFile(zipfile, 'x') as archive:
        for path, data in sorted(items.items()):
            info = ZipInfo(NAME + '/' + path, (2026, 12, 30, 0, 0, 0))
            info.create_system = 0
            info.external_attr = 32
            archive.writestr(info, data, compress_type=ZIP_DEFLATED, compresslevel=9)
    with ZipFile(zipfile) as check:
        if check.testzip() is not None:
            raise SystemExit('ZIP integrity failure.')
    checksums = digest(zipfile) + '  ' + zipfile.name + '\n'
    (dest / 'SHA256SUMS.txt').write_bytes(checksums.encode())
    print(checksums)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('larp', type=Path, help='Official Kerosene-0.11.1-alpha-larp.zip')
    p.add_argument('--build', type=Path, default=ROOT/'build')
    p.add_argument('--out', type=Path, default=ROOT/'dist')
    p.add_argument('--beta1', type=Path, help='Also test upgrades from the original Beta 1 Windows PC ZIP.')
    p.add_argument('--beta2', type=Path, help='Also test upgrades from the original Beta 2 Windows PC ZIP.')
    p.add_argument('--beta3', type=Path, help='Also test upgrades from the original Beta 3 Windows PC ZIP.')
    p.add_argument('--beta4', type=Path, help='Also test upgrades from the original Beta 4 Windows PC ZIP.')
    p.add_argument('--vise', type=Path, help='Test the Darner layout against the VISE Runner Bundle 1.1.0 ZIP.')
    p.add_argument('--test-only', action='store_true')
    a = p.parse_args()
    stage = a.build.resolve()
    plugin = stage / 'source/build/Kerosene.asi'
    exe = compile_and_check(a.larp.resolve(), plugin, stage, a.beta1, a.beta2, a.beta3, a.beta4, a.vise)
    if not a.test_only:
        bundle(exe, plugin, a.out.resolve())


if __name__ == '__main__':
    main()


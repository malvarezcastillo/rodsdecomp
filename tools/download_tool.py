import argparse
import hashlib
from pathlib import Path
from get_platform import get_platform
import zipfile
import io
import requests
import stat

root_path = Path(__file__).parent.parent


platform = get_platform()
if platform is None:
    exit(1)

parser = argparse.ArgumentParser()
parser.add_argument("tool")
parser.add_argument("tag")
parser.add_argument("--path", type=Path, required=True)
args = parser.parse_args()


def dsd_url(tag: str) -> str:
    return f'https://github.com/AetiasHax/ds-decomp/releases/download/{tag}/dsd-{platform.system}-{platform.machine}{platform.exe}'

def mwccarm_url(tag: str) -> str:
    return 'http://decomp.aetias.com/files/mwccarm.zip'

def wibo_url(tag: str) -> str:
    return f'https://github.com/decompals/wibo/releases/download/{tag}/wibo-{platform.machine}'

def objdiff_url(tag: str) -> str:
    return f'https://github.com/encounter/objdiff/releases/download/{tag}/objdiff-cli-{platform.system}-{platform.machine}{platform.exe}'

def sjiswrap_url(tag: str) -> str:
    return f'https://github.com/encounter/sjiswrap/releases/download/{tag}/sjiswrap-windows-x86.exe'

TOOLS = {
    "dsd": dsd_url,
    "mwccarm": mwccarm_url,
    "wibo": wibo_url,
    "objdiff": objdiff_url,
    "sjiswrap": sjiswrap_url,
}

# SHA-256 of the files this project was set up with, by file name and tag. Update together with the versions in
# configure.py. mwccarm.zip is served over plain HTTP, so this is its only integrity check.
SHA256 = {
    ("dsd-linux-x86_64", "v0.12.1"): "256edde804dd8e5d7bc4c0e4187f85244ee4cd1f42bb427502e01fda6af43ceb",
    ("dsd-windows-x86_64.exe", "v0.12.1"): "5917df26bffc05d4752276a2e0b1edd21bd6e920aabe1992be8a50efc9d10932",
    ("mwccarm.zip", "latest"): "6f7b16098d2b1bc9b45b278f6e6e24327c4da9b3ebf7924be1afd4a721d83976",
    ("wibo-x86_64", "1.1.0"): "b9ab9f2c5eb014bc79a97f1a2bee9a7ab177d905a7d2f637da5735820021c40c",
    ("objdiff-cli-linux-x86_64", "v3.8.3"): "e823ae932a56c68dcd86b68d12f2268c953e0c027402162c8a6dfa6a00d65008",
    ("objdiff-cli-windows-x86_64.exe", "v3.8.3"): "dd12dfb5e9e94a7f6c949a37e1815963cf2cffe4c87b4999b7ebc8c15b398a1f",
    ("sjiswrap-windows-x86.exe", "v1.2.2"): "01d50fa1148cfc3c3b16658c6c9b1c0d9f5324cde79ed6c09ef8353af9d63adf",
}


download_url = TOOLS[args.tool](args.tag)
file_name = download_url.rsplit('/', 1)[-1]
print(f'\nDownloading {args.tool} {args.tag}...')
response = requests.get(download_url)
response.raise_for_status()

actual = hashlib.sha256(response.content).hexdigest()
expected = SHA256.get((file_name, args.tag))
if expected is None:
    print(f'{file_name} {args.tag} has no pinned SHA-256 (got {actual})')
elif actual != expected:
    print(f'{file_name} {args.tag}: SHA-256 mismatch, expected {expected}, got {actual}')
    exit(1)

if download_url.endswith('.zip'):
    zip_file = zipfile.ZipFile(io.BytesIO(response.content))
    zip_file.extractall(args.path)
else:
    out_path: Path = args.path
    with out_path.open('wb') as f:
        f.write(response.content)
    out_path.chmod(out_path.stat().st_mode | stat.S_IEXEC)

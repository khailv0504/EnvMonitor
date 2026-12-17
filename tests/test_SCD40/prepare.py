"""Tạo sketch Arduino độc lập từ đúng mã firmware đang có trong repo."""
from pathlib import Path
from shutil import copyfile
from tempfile import mkdtemp

source = Path(__file__).resolve().parent
firmware = source.parents[1] / "firmware" / "EnvMonitor"
files = [firmware / name for name in (
    "Config.h", "SensorData.h", "SCD40Module.h", "SCD40Module.cpp"
)] + [source / "test_SCD40.ino"]
for file in files:
    if not file.is_file() or not file.read_bytes().strip():
        raise SystemExit(f"Thiếu hoặc trống {file}. Hãy chép for-repo vào repo trước.")
target = Path(mkdtemp(prefix="EnvMonitor_")) / "test_SCD40"
target.mkdir()
for file in files:
    copyfile(file, target / file.name)
print(target / "test_SCD40.ino")

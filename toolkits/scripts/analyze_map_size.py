#!/usr/bin/env python3
"""
解析 Keil MDK (.map) 或 GNU ld (.map) 链接映射文件，提取总 Flash/RAM 占用与大模块排行，
避免让 AI 直接读取数万行的原始 .map 文件浪费上下文。
用法: python analyze_map_size.py path/to/firmware.map
"""
import re
import sys
from pathlib import Path

KEIL_SUMMARY_RE = re.compile(r"Total\s+(RO|RW|ROM)\s+Size.*\(\s*([\d.]+)\s*kB\)", re.IGNORECASE)
KEIL_MODULE_RE = re.compile(
    r"^\s*(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+([A-Za-z0-9_.\-]+\.o)\b"
)


def analyze_map(map_path: Path) -> int:
    if not map_path.exists():
        print(f"[ERROR] 未找到 .map 文件: {map_path}")
        return 1

    lines = map_path.read_text(encoding="utf-8", errors="ignore").splitlines()

    # 1. 尝试识别 Keil ArmLink / ARMCC / ArmClang .map 格式
    keil_totals = [line.strip() for line in lines if KEIL_SUMMARY_RE.search(line)]
    if keil_totals:
        print(f"=== Keil Map Memory Summary ({map_path.name}) ===")
        for item in keil_totals[-3:]:
            print("  " + item)

        modules = []
        for line in lines:
            m = KEIL_MODULE_RE.match(line)
            if m:
                code, ro_data, rw_data, zi_data = int(m.group(1)), int(m.group(3)), int(m.group(4)), int(m.group(5))
                flash_bytes = code + ro_data + rw_data
                ram_bytes = rw_data + zi_data
                modules.append((ram_bytes, flash_bytes, m.group(7)))

        if modules:
            print("\n--- Top 10 RAM (RW + ZI) Consumers ---")
            for ram_b, flash_b, name in sorted(modules, reverse=True)[:10]:
                print(f"  {name:<30} RAM: {ram_b:>7} B | Flash: {flash_b:>7} B")
        return 0

    # 2. 回退提取 GNU ld (.map) Memory Configuration 与关键段汇总
    print(f"=== GNU LD Map Summary ({map_path.name}) ===")
    in_mem_cfg = False
    printed = 0
    for line in lines:
        if "Memory Configuration" in line:
            in_mem_cfg = True
        if in_mem_cfg:
            print(line)
            printed += 1
            if printed > 15 or line.strip().startswith("Linker script and memory map"):
                break
    return 0


if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Usage: python analyze_map_size.py <path_to_map_file>")
        sys.exit(2)
    sys.exit(analyze_map(Path(sys.argv[1])))

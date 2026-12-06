#!/usr/bin/env python3
"""
零 Token 架构边界守卫脚本：
扫描纯业务目录（默认 User/app），拦截违规引入底层硬件头文件或动态堆内存分配调用。
用法: python check_arch_deps.py User/app
"""
import re
import sys
from pathlib import Path

FORBIDDEN_INCLUDES = re.compile(
    r'^\s*#\s*include\s*[<"](main\.h|stm32[a-z0-9_]*\.h|core_cm[a-z0-9_]*\.h|cmsis_[a-z0-9_]*\.h)[>"]',
    re.IGNORECASE,
)
FORBIDDEN_HEAP = re.compile(r'\b(malloc|calloc|realloc|free)\s*\(')


def scan_dir(root: Path) -> list[str]:
    violations: list[str] = []
    if not root.exists():
        print(f"[SKIP] Directory does not exist: {root}")
        return violations

    for path in sorted(root.rglob("*")):
        if path.suffix.lower() not in {".c", ".h", ".cpp", ".hpp"}:
            continue
        text = path.read_text(encoding="utf-8", errors="ignore")
        for idx, line in enumerate(text.splitlines(), start=1):
            stripped = line.strip()
            if stripped.startswith("//") or stripped.startswith("/*") or stripped.startswith("*"):
                continue
            if FORBIDDEN_INCLUDES.search(line):
                violations.append(f"{path}:{idx}: [架构越界] 业务层禁止包含硬件头文件 -> {stripped}")
            if FORBIDDEN_HEAP.search(line):
                violations.append(f"{path}:{idx}: [内存红线] 禁止动态堆内存调用 -> {stripped}")
    return violations


def main() -> int:
    target = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("User/app")
    issues = scan_dir(target)
    if issues:
        print(f"[FAIL] 发现 {len(issues)} 处架构/安全红线违规：")
        for item in issues:
            print("  " + item)
        return 1
    print(f"[PASS] 架构依赖与内存红线检查通过 ({target})")
    return 0


if __name__ == "__main__":
    sys.exit(main())

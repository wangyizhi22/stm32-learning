#!/bin/bash
# 用法: ./编译检查.sh 你的文件.c
# 作用: 用 clang 严格编译 + AddressSanitizer/UBSan 运行，自动抓越界、野指针、未定义行为。

if [ $# -ne 1 ]; then
    echo "用法: ./编译检查.sh 你的文件.c"
    exit 1
fi

src="$1"
if [ ! -f "$src" ]; then
    echo "找不到文件: $src"
    exit 1
fi

out="/tmp/c_check_$$"

echo "==> 编译: $src"
if ! clang -std=c11 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined "$src" -o "$out"; then
    echo "==> 编译失败"
    exit 1
fi

echo "==> 编译通过，开始运行（输入请手动输入）"
echo "----------------------------------------"
ASAN_OPTIONS=detect_leaks=0 "$out"
status=$?
echo "----------------------------------------"
echo "==> 程序退出码: $status"

rm -f "$out"
exit $status

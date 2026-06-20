# ============================================
# CPPCuda 项目编译命令
# 使用 CMake Presets (debug / release)
# ============================================

.PHONY: all configure build test clean rebuild run list help

# 默认
all: configure build test

# === CMake 配置 ===
configure:
	cmake --preset debug

# === 编译 ===
build: configure
	cmake --build --preset debug

# === 运行测试 ===
test: build
	ctest --preset debug

# === 直接运行测试可执行文件（可看到 kernel printf 输出） ===
run: build
	./build/Debug/bin/LearnCPPCuda_Test

# === 清理 ===
clean:
	rm -rf build/Debug build/Release

# === 完全重建 ===
rebuild: clean all

# === 列出可用测试 ===
list: build
	./build/Debug/bin/LearnCPPCuda_Test --gtest_list_tests

# === 帮助 ===
help:
	@echo "CPPCuda 项目编译命令:"
	@echo ""
	@echo "  make              # 配置 → 编译 → 测试"
	@echo "  make configure    # 仅 CMake 配置"
	@echo "  make build        # 仅编译"
	@echo "  make test         # 仅运行测试"
	@echo "  make run          # 直接运行测试（可看到 kernel printf）"
	@echo "  make list         # 列出所有测试用例"
	@echo "  make clean        # 清理构建目录"
	@echo "  make rebuild      # 清理后重新构建"

# ============================================
# LearnOpenCV_Test 测试模块配置
# 此文件由 scripts/generate_test_rules.sh 自动生成
# 请勿手动编辑，运行脚本即可更新
# ============================================

TEST_EXECUTABLE := LearnOpenCV_Test
TEST_SRC_DIR := tests

# 构建目录检测
ifneq ($(wildcard build-Debug),)
    BUILD_DIR_DEBUG_ACTUAL := build-Debug
else
    BUILD_DIR_DEBUG_ACTUAL := build-debug
endif

TEST_EXEC_DEBUG := $(firstword $(wildcard $(BUILD_DIR_DEBUG_ACTUAL)/bin/$(TEST_EXECUTABLE)) $(wildcard $(BUILD_DIR_DEBUG_ACTUAL)/$(TEST_EXECUTABLE)))

# ============================================
# 构建检查
# ============================================

build-debug-check:
	@if [ ! -f "$(TEST_EXEC_DEBUG)" ]; then \
		echo "Building Debug version..."; \
		$(MAKE) debug; \
	fi

# ============================================
# Chapter_5_Kernels_cuda 测试规则
# ============================================

.PHONY: Chapter_5_Kernels_cuda
Chapter_5_Kernels_cuda: build-debug-check
	@echo "========================================"
	@echo "Running all tests in Chapter_5_Kernels_cuda.cc"
	@echo "========================================"
	@$(TEST_EXEC_DEBUG) --gtest_filter="*AddSingleBlock*:*Add2MultiBlock*:*ThrustTester*"

.PHONY: Chapter_5_Kernels_cuda.AddSingleBlock
Chapter_5_Kernels_cuda.AddSingleBlock: build-debug-check
	@echo "Running AddSingleBlock..."
	@$(TEST_EXEC_DEBUG) --gtest_filter="*AddSingleBlock*"

.PHONY: Chapter_5_Kernels_cuda.Add2MultiBlock
Chapter_5_Kernels_cuda.Add2MultiBlock: build-debug-check
	@echo "Running Add2MultiBlock..."
	@$(TEST_EXEC_DEBUG) --gtest_filter="*Add2MultiBlock*"

.PHONY: Chapter_5_Kernels_cuda.ThrustTester
Chapter_5_Kernels_cuda.ThrustTester: build-debug-check
	@echo "Running ThrustTester..."
	@$(TEST_EXEC_DEBUG) --gtest_filter="*ThrustTester*"


# ============================================
# Chapter_X_Thrust_cuda 测试规则
# ============================================

.PHONY: Chapter_X_Thrust_cuda
Chapter_X_Thrust_cuda: build-debug-check
	@echo "========================================"
	@echo "Running all tests in Chapter_X_Thrust_cuda.cc"
	@echo "========================================"
	@$(TEST_EXEC_DEBUG) --gtest_filter="*ThrustDeviceVectorCopy*:*ThrustSort*:*ThrustReduce*:*ThrustTransform*:*ThrustSequenceAndFill*:*ThrustCount*:*GetCUDAInfoTester*"

.PHONY: Chapter_X_Thrust_cuda.ThrustDeviceVectorCopy
Chapter_X_Thrust_cuda.ThrustDeviceVectorCopy: build-debug-check
	@echo "Running ThrustDeviceVectorCopy..."
	@$(TEST_EXEC_DEBUG) --gtest_filter="*ThrustDeviceVectorCopy*"

.PHONY: Chapter_X_Thrust_cuda.ThrustSort
Chapter_X_Thrust_cuda.ThrustSort: build-debug-check
	@echo "Running ThrustSort..."
	@$(TEST_EXEC_DEBUG) --gtest_filter="*ThrustSort*"

.PHONY: Chapter_X_Thrust_cuda.ThrustReduce
Chapter_X_Thrust_cuda.ThrustReduce: build-debug-check
	@echo "Running ThrustReduce..."
	@$(TEST_EXEC_DEBUG) --gtest_filter="*ThrustReduce*"

.PHONY: Chapter_X_Thrust_cuda.ThrustTransform
Chapter_X_Thrust_cuda.ThrustTransform: build-debug-check
	@echo "Running ThrustTransform..."
	@$(TEST_EXEC_DEBUG) --gtest_filter="*ThrustTransform*"

.PHONY: Chapter_X_Thrust_cuda.ThrustSequenceAndFill
Chapter_X_Thrust_cuda.ThrustSequenceAndFill: build-debug-check
	@echo "Running ThrustSequenceAndFill..."
	@$(TEST_EXEC_DEBUG) --gtest_filter="*ThrustSequenceAndFill*"

.PHONY: Chapter_X_Thrust_cuda.ThrustCount
Chapter_X_Thrust_cuda.ThrustCount: build-debug-check
	@echo "Running ThrustCount..."
	@$(TEST_EXEC_DEBUG) --gtest_filter="*ThrustCount*"

.PHONY: Chapter_X_Thrust_cuda.GetCUDAInfoTester
Chapter_X_Thrust_cuda.GetCUDAInfoTester: build-debug-check
	@echo "Running GetCUDAInfoTester..."
	@$(TEST_EXEC_DEBUG) --gtest_filter="*GetCUDAInfoTester*"


# ============================================
# CUDA_Info_cuda 测试规则
# ============================================

.PHONY: CUDA_Info_cuda
CUDA_Info_cuda: build-debug-check
	@echo "========================================"
	@echo "Running all tests in CUDA_Info_cuda.cc"
	@echo "========================================"
	@$(TEST_EXEC_DEBUG) --gtest_filter="*CUDAInfoTester*"

.PHONY: CUDA_Info_cuda.CUDAInfoTester
CUDA_Info_cuda.CUDAInfoTester: build-debug-check
	@echo "Running CUDAInfoTester..."
	@$(TEST_EXEC_DEBUG) --gtest_filter="*CUDAInfoTester*"



# ============================================
# 辅助功能
# ============================================

.PHONY: list-test-files
list-test-files:
	@echo "Available test files:"
	@for file in $(TEST_FILES); do echo "  - $$file"; done
	@echo ""
	@echo "Usage examples:"
	@echo "  make <test_filename>                    # Run all tests in a file"
	@echo "  make <test_filename>.<test_case>        # Run specific test case"
	@echo "  make list-all-tests                     # List all test cases"

.PHONY: list-all-tests
list-all-tests: build-debug-check
	@echo "All test cases in $(TEST_EXECUTABLE):"
	@echo "========================================"
	@$(TEST_EXEC_DEBUG) --gtest_list_tests

.PHONY: test-all
test-all: build-debug-check
	@echo "Running all tests..."
	@$(TEST_EXEC_DEBUG)

# 运行匹配模式的测试
test-pattern-%: build-debug-check
	@pattern="$*"; \
	echo "Running tests matching pattern: $$pattern"; \
	$(TEST_EXEC_DEBUG) --gtest_filter="*$$pattern*"


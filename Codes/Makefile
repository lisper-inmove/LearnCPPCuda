# ============================================================================
#  自动生成的测试 Makefile
#  运行 ./gen_test_makefile.sh 重新生成
# ============================================================================

BUILD_DIR := build/Debug
TEST_BIN  := $(BUILD_DIR)/bin/LearnCPPCuda_Test
SUITE     := Tester
NO_COLOR  :=

# 检测终端是否支持颜色
ifeq ($(shell test -t 1 && echo yes),yes)
  GREEN  := \033[0;32m
  RED    := \033[0;31m
  YELLOW := \033[0;33m
  RESET  := \033[0m
else
  GREEN  :=
  RED    :=
  YELLOW :=
  RESET  :=
endif

# ── list 目标 ──────────────────────────────────────────────────────────────

.PHONY: list
list:
	@echo "$(YELLOW)=== 可用测试目标 ($(words $(TESTS)) 个) ===$(RESET)"
	@$(foreach t,$(TESTS),echo "  make $(t)";)

# ── help ───────────────────────────────────────────────────────────────────

.PHONY: help
help:
	@echo "用法:"
	@echo "  make <测试名>     运行单个测试"
	@echo "  make list         列出所有测试"
	@echo "  make all          运行全部测试"
	@echo "  make build        编译测试二进制"
	@echo "  make regen        重新生成此 Makefile"

# ── build ──────────────────────────────────────────────────────────────────

.PHONY: build
build:
	@echo "[build] 编译 $(TEST_BIN)..."
	@cmake --build $(BUILD_DIR) --target LearnCPPCuda_Test -- -j$$(nproc)

# ── all ────────────────────────────────────────────────────────────────────

.PHONY: all
all: build
	@echo "$(YELLOW)=== 运行全部测试 ===$(RESET)"
	@$(TEST_BIN)

# ── regen ──────────────────────────────────────────────────────────────────

.PHONY: regen
regen:
	@./gen_test_makefile.sh

# ── 单个测试模板 ───────────────────────────────────────────────────────────

define TEST_TEMPLATE
.PHONY: $(1)
$(1): build
	@printf "$(YELLOW)[$(1)]$(RESET) "
	@$(TEST_BIN) --gtest_filter="$(SUITE).$(1)" \
		&& printf "$(GREEN)PASS$(RESET)\n" \
		|| printf "$(RED)FAIL$(RESET)\n"
endef

TESTS :=

TESTS += CUDAInfoTester
$(eval $(call TEST_TEMPLATE,CUDAInfoTester))

TESTS += AddSingleBlock
$(eval $(call TEST_TEMPLATE,AddSingleBlock))

TESTS += Add2MultiBlock
$(eval $(call TEST_TEMPLATE,Add2MultiBlock))

TESTS += ThrustTester
$(eval $(call TEST_TEMPLATE,ThrustTester))

TESTS += ThrustDeviceVectorCopy
$(eval $(call TEST_TEMPLATE,ThrustDeviceVectorCopy))

TESTS += ThrustSort
$(eval $(call TEST_TEMPLATE,ThrustSort))

TESTS += ThrustReduce
$(eval $(call TEST_TEMPLATE,ThrustReduce))

TESTS += ThrustTransform
$(eval $(call TEST_TEMPLATE,ThrustTransform))

TESTS += ThrustSequenceAndFill
$(eval $(call TEST_TEMPLATE,ThrustSequenceAndFill))

TESTS += ThrustCount
$(eval $(call TEST_TEMPLATE,ThrustCount))

TESTS += GetCUDAInfoTester
$(eval $(call TEST_TEMPLATE,GetCUDAInfoTester))


# ============================================================================

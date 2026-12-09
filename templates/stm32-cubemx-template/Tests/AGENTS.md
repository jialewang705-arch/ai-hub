# Host Unit Testing Guidelines (`Tests/`)

1. **脱离开发板秒测逻辑**：本目录仅编译 `User/app/`、`E:/ai-hub/common-libs/` 与测试桩 `Tests/mocks/`，使用轻量 Unity 框架在 PC 宿主机运行。
2. **必测四象限**：(1) 正常业务流转；(2) Mock 返回 `HAL_IF_ERR_TIMEOUT` / `HAL_IF_ERR_CRC` 故障注入；(3) 0 字节、满帧、跨包粘包/半包边界；(4) `uint32_t` 时间戳回绕与故障自愈恢复。
3. **零真实延时**：测试通过手动递增伪造时钟 `fake_now_ms += 10` 验证超时逻辑，全量单测运行时间应控制在 1 秒以内。

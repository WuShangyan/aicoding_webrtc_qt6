# XRTCEngine 动态库与 UI 接入

## 目标

构建独立的 `xrtc_engine` 动态库。Qt UI 通过公开头文件 `ixrtc_engine.h` 创建和销毁引擎实例，具体实现封装在库内。本轮建立接口和生命周期，音视频能力后续通过同一接口逐步加入。

## 接口与构建

- `IXRTCEngine` 提供公有纯虚析构函数，在库内用 `= default` 定义，使接口保持抽象。静态工厂 `IXRTCEngine::Create()` 每次返回一个新的 `std::unique_ptr<IXRTCEngine>`，由调用方自动释放。
- `XRTCEngineImpl final` 定义在 Engine 的 `.cpp` 文件内。CMake 将接口头文件和生成的 `xrtc_engine_export.h` 放入公开头文件目录，只对外导出接口所需的符号。 [CMake 导出头文件说明](https://cmake.org/cmake/help/v3.21/module/GenerateExportHeader.html)
- `webrtc_client` 私有链接 `xrtc_engine`，在 C++ 启动入口创建实例并持有至应用退出。UI 源码只包含 `ixrtc_engine.h`。
- 安装时一起交付公开头文件和动态库。macOS 在 Qt 部署前将动态库装入应用的 `Contents/Frameworks`，通过包内相对路径加载。Windows 将 DLL 与可执行程序放在同一目录，并安装导入库。Linux 将 `.so` 装入标准库目录，沿用 Qt 配置的相对运行时搜索路径。 [Qt 部署说明](https://doc.qt.io/qt-6.5/qt-generate-deploy-qml-app-script.html) · [Qt 运行时搜索路径说明](https://doc.qt.io/qt-6.5/qt-standard-project-setup.html)

## 验收

- 重新执行项目的 Release 配置、编译和安装流程。从安装目录启动 macOS 应用，验证动态库加载和应用正常退出，并检查导出符号中只有公开接口相关符号。
- 用临时 C++ 程序仅依赖已安装的头文件和动态库，验证工厂返回两个不同的有效实例，并能通过接口指针自动销毁。复跑现有 QML 测试。计划阶段首次运行有一项窗口激活失败，全量复跑 18 项通过。
- 本机验收覆盖 macOS arm64。Windows 和 Linux 的运行验收在对应环境完成。

## 文档

恢复写入权限后，先原样归档本计划并补记本次提示词原文，再开始实施。同步更新 README、构建说明和会话开发文档，记录实际构建与验证结果，并核对迭代索引的锚点和行号。

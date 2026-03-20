# Qt Client 重构说明

本工程按照新的约束重新整理为 **CMake + Qt + GoogleTest** 形式，并统一采用以下目录：

```text
qt_client/
├── CMakeLists.txt
├── app/        # 程序入口
├── include/    # 各模块头文件
├── src/        # 各模块实现及子模块 CMakeLists.txt
├── tests/      # GoogleTest 单元测试
└── res/        # qrc、默认规则、样式文件
```

## 模块划分

- `common`：通用数据结构、常量、JSON/字符串工具
- `content_extractor`：文件内容提取与文本归一化
- `rule_engine`：规则解析与正则匹配
- `log_manager`：日志内存管理与持久化
- `api_client`：规则拉取与日志上传
- `detection_service`：提取 + 匹配的组合服务
- `file_monitor`：目录监控与定时扫描
- `ui`：客户端主界面

## 构建方式

### 1. 常规构建

```bash
cmake -S . -B build
cmake --build build
```

### 2. 运行客户端

```bash
./build/app/QtClientApp
```

Windows 下可直接在 Qt Creator 中打开根目录 `CMakeLists.txt`，或执行：

```bash
cmake -S . -B build -G Ninja
cmake --build build
```

## 单元测试

```bash
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

## 覆盖率

工程已经提供 `coverage` 目标，并设置了 **85% 行覆盖率硬门槛**。  
建议在 **GCC / Clang + gcovr** 环境下启用：

```bash
cmake -S . -B build -DBUILD_TESTING=ON -DENABLE_COVERAGE=ON
cmake --build build
cmake --build build --target coverage
```

覆盖率统计默认聚焦 `src/` 下核心业务模块，排除 `app/`、`tests/` 与 `src/ui/` 这类以界面胶水代码为主的目录。

## 说明

1. 所有头文件与源码文件均已按新的命名规范重新命名。
2. Qt 相关类统一使用新式信号槽连接。
3. 资源文件统一通过 `.qrc` 管理。
4. 单元测试统一基于 GoogleTest，网络测试使用本地临时 HTTP 服务完成。

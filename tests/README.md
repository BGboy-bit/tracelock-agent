# tests 目录说明

本目录统一存放 GoogleTest 单元测试。

## 已覆盖模块

- common
- content_extractor
- rule_engine
- log_manager
- detection_service
- file_monitor
- api_client

## 覆盖率门槛

`tests/CMakeLists.txt` 中已经定义 `coverage` 目标，并通过：

```bash
--fail-under-line 85
```

将 **85% 行覆盖率** 设为硬门槛。  
执行方式如下：

```bash
cmake -S . -B build -DBUILD_TESTING=ON -DENABLE_COVERAGE=ON
cmake --build build
cmake --build build --target coverage
```

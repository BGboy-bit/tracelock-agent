/*******************************************************************************
 * 
 *
 * @file Constants.h
 * @brief 定义客户端公共常量。
 *
 * @version 0.0.1
 * @author junzhe.zhu
 * @email
 * @date 2026-03-20
 *
 *******************************************************************************/

#ifndef QT_CLIENT_COMMON_CONSTANTS_H
#define QT_CLIENT_COMMON_CONSTANTS_H

#include <QString>

namespace dlp_client
{
constexpr int kDefaultScanIntervalMs = 3000; ///< 默认扫描间隔，单位毫秒。
constexpr int kMaxPreviewTextLength = 72;    ///< 日志预览最大长度。

inline const QString kDefaultServerBaseUrl = QStringLiteral("http://127.0.0.1:5000"); ///< 默认服务端地址。
inline const QString kDefaultClientId = QStringLiteral("qt-client-001");               ///< 默认客户端标识。
} // namespace dlp_client

#endif // QT_CLIENT_COMMON_CONSTANTS_H

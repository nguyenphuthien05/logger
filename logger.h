#ifndef LOGGER_H
#define LOGGER_H

#include <stdarg.h>

// Định nghĩa 8 cấp độ log theo tiêu chuẩn syslog
// Giá trị càng nhỏ, mức độ ưu tiên càng cao.
typedef enum {
    LOG_EMERGENCY = 0,
    LOG_ALERT,
    LOG_CRITICAL,
    LOG_ERROR,
    LOG_WARNING,
    LOG_NOTICE,
    LOG_INFO,
    LOG_DEBUG
} LogLevel;

// Khởi tạo logger. Truyền NULL vào filepath nếu chỉ muốn in ra console.
void logger_init(const char* filepath, LogLevel min_level);

// Đóng file log và dọn dẹp
void logger_close(void);

// Thay đổi mức lọc log tại thời điểm chạy
void logger_set_level(LogLevel level);

// Hàm ghi log 
void logger_log(LogLevel level, const char* file, int line, const char* format, ...);

// Macro tiện lợi tự động chèn __FILE__ và __LINE__
// Sử dụng __VA_ARGS__ để truyền danh sách tham số vô hạn
#define LOG_MESSAGE(level, ...) logger_log(level, __FILE__, __LINE__, __VA_ARGS__)

#endif
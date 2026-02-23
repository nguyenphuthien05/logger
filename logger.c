#include "logger.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// --- TRẠNG THÁI NỘI BỘ CỦA MODULE (Sử dụng static để đóng gói) ---
static FILE* log_file = NULL;
static LogLevel current_min_level = LOG_DEBUG;

// Mảng chuỗi tương ứng với enum LogLevel để in ra màn hình
static const char* level_strings[] = {
    "EMERGENCY",
    "ALERT",
    "CRITICAL",
    "ERROR",
    "WARNING",
    "NOTICE",
    "INFO",
    "DEBUG"
};

// --- TRIỂN KHAI CÁC HÀM ---

void logger_init(const char* filepath, LogLevel min_level) {
    current_min_level = min_level;
    
    if (filepath != NULL) {
        log_file = fopen(filepath, "a"); // Mở file chế độ append (ghi tiếp)
        if (log_file == NULL) {
            fprintf(stderr, "Failed to open log file: %s\n", filepath);
        }
    }
}

void logger_close(void) {
    if (log_file != NULL) {
        fclose(log_file);
        log_file = NULL;
    }
}

void logger_set_level(LogLevel level) {
    current_min_level = level;
}

void logger_log(LogLevel level, const char* file, int line, const char* format, ...) {
    // 1. Lọc theo cấp độ: Nếu mức độ log lớn hơn mức cho phép (tức ưu tiên thấp hơn) -> Bỏ qua
    if (level > current_min_level) {
        return;
    }

    // 2. Lấy thời gian hiện tại
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    char time_buf[25];
    // Định dạng: YYYY-MM-DD HH:MM:SS
    strftime(time_buf, sizeof(time_buf), "%Y-%m-%d %H:%M:%S", t);

    // 3. Xử lý chuỗi format với danh sách đối số thay đổi (stdarg)
    char message_buf[1024]; // Buffer chứa nội dung tin nhắn
    va_list args;
    va_start(args, format);
    // Sử dụng vsnprintf để định dạng chuỗi an toàn, tránh tràn bộ đệm
    vsnprintf(message_buf, sizeof(message_buf), format, args);
    va_end(args);

    // 4. Xác định luồng xuất console (stderr cho lỗi, stdout cho thông tin)
    FILE* console_stream = (level <= LOG_ERROR) ? stderr : stdout;

    // 5. Ghi log ra Console
    fprintf(console_stream, "[%s] [%s] [%s:%d] - %s\n", 
            time_buf, level_strings[level], file, line, message_buf);

    // 6. Ghi log ra File (nếu file đã được cấu hình)
    if (log_file != NULL) {
        fprintf(log_file, "[%s] [%s] [%s:%d] - %s\n", 
                time_buf, level_strings[level], file, line, message_buf);
        fflush(log_file); // Ép ghi xuống đĩa ngay lập tức, chống mất log khi crash
    }
}
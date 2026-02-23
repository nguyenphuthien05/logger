#include "logger.h"
#include <stdio.h>

int main() {
    // Khởi tạo logger, ghi ra file "app.log", chỉ nhận log từ mức INFO trở lên (0->6)
    // Các log mức DEBUG (7) sẽ bị bỏ qua.
    logger_init("app.log", LOG_INFO);

    printf("--- Test 1: Muc log ban dau la LOG_INFO ---\n");
    
    // Ghi log cơ bản
    LOG_MESSAGE(LOG_INFO, "System started successfully.");
    
    // Ghi log kèm biến số (variadic)
    int port = 8080;
    LOG_MESSAGE(LOG_NOTICE, "Server is listening on port %d", port);
    
    // Ghi log lỗi (Sẽ in ra stderr)
    const char* db_name = "users_db";
    LOG_MESSAGE(LOG_ERROR, "Failed to connect to database '%s'", db_name);
    
    // Log này sẽ KHÔNG được hiển thị vì mức hiện tại là INFO (ưu tiên cao hơn DEBUG)
    LOG_MESSAGE(LOG_DEBUG, "This debug message should NOT be visible.");

    printf("\n--- Test 2: Thay doi muc log xuong LOG_DEBUG ---\n");
    
    // Thay đổi mức lọc tại runtime
    logger_set_level(LOG_DEBUG);
    
    // Log này bây giờ SẼ được hiển thị
    LOG_MESSAGE(LOG_DEBUG, "This debug message SHOULD be visible now. Value: %f", 3.1415);
    LOG_MESSAGE(LOG_EMERGENCY, "SYSTEM FAILURE! SHUTTING DOWN!");

    // Dọn dẹp
    logger_close();
    
    return 0;
}
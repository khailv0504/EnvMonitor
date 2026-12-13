# EnvMonitor

**Hệ thống giám sát môi trường sử dụng ESP32**

## 1. Giới thiệu dự án

EnvMonitor là dự án xây dựng hệ thống giám sát các thông số môi trường sử dụng vi điều khiển ESP32 và các cảm biến chuyên dụng.

Hệ thống thực hiện thu thập, xử lý và lưu trữ dữ liệu cảm biến, phục vụ việc theo dõi và đánh giá các điều kiện môi trường.

## 2. Phần cứng sử dụng

- ESP32: Vi điều khiển trung tâm, đảm nhiệm việc thu thập và xử lý dữ liệu.
- DHT11/DHT22: Cảm biến đo nhiệt độ và độ ẩm.
- SCD40: Cảm biến đo nồng độ CO₂.

*Danh sách phần cứng sẽ được cập nhật theo cấu hình thực tế của dự án.*

## 3. Cấu trúc thư mục

```text
EnvMonitor/
├── README.md
├── firmware/       # Chương trình chạy trên ESP32
├── tests/          # Các chương trình kiểm thử từng module
├── data/           # Dữ liệu thực nghiệm định dạng CSV
├── figures/        # Biểu đồ và hình ảnh kết quả
└── docs/           # Tài liệu kỹ thuật, sơ đồ và báo cáo
```

## 4. Tổ chức mã nguồn

Thư mục `firmware/EnvMonitor/` chứa chương trình chính và các module chức năng:

- `EnvMonitor.ino`: Chương trình chính.
- `Config.h`: Các thông số cấu hình chung.
- `SensorData.h`: Cấu trúc dữ liệu cảm biến dùng chung.
- `DHT11Reader.h/.cpp`: Module giao tiếp và đọc dữ liệu từ cảm biến DHT11.
- `TemperatureModule.h/.cpp`: Module xử lý dữ liệu nhiệt độ.
- `HumidityModule.h/.cpp`: Module xử lý dữ liệu độ ẩm.
- `SCD40Module.h/.cpp`: Module giao tiếp và xử lý dữ liệu từ cảm biến SCD40.

## 5. Quy trình làm việc nhóm

Dự án được phát triển bởi nhóm gồm 5 thành viên.

Các quy tắc làm việc:

- Mỗi thành viên phụ trách một module hoặc nhiệm vụ được phân công.
- Sử dụng GitHub để lưu trữ và quản lý mã nguồn chung.
- Các thành viên làm việc trên các nhánh (Branch) riêng.
- Những thay đổi cần được kiểm tra trước khi tích hợp vào nhánh chính `main`.
- Thường xuyên cập nhật mã nguồn để đảm bảo tính đồng bộ giữa các thành viên.

## 6. Trạng thái dự án

Hiện tại, dự án đang trong giai đoạn thiết lập cấu trúc thư mục và chuẩn bị triển khai các module chức năng.

Các nội dung về mã nguồn, kết quả kiểm thử và tài liệu kỹ thuật sẽ được cập nhật trong quá trình phát triển.

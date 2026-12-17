# Kiểm thử SCD40 trên ESP32

Sketch này chỉ đo CO₂ bằng module của nhóm. Không cần DHT11 hoặc HumidityModule.

## Chuẩn bị

1. Trong Arduino IDE 2.x, cài gói board esp32 của Espressif và chọn ESP32 Dev Module cho ESP32-WROOM-32. Cài Sensirion I2C SCD4x 1.1.0 cùng Sensirion Core 0.7.3. Đây là hai phiên bản đã dùng để kiểm thử C++ trên máy tính.
2. Tại thư mục gốc EnvMonitor, chạy lệnh dưới bằng Python 3. Mở file .ino ở đường dẫn vừa in ra. Thư mục tạm chứa sketch cùng Config.h, SensorData.h, SCD40Module.h và SCD40Module.cpp lấy từ firmware. Chạy lại lệnh sau mỗi lần sửa mã nguồn.

~~~powershell
python tests/test_SCD40/prepare.py
~~~

Nếu không dùng Python, tạo thư mục test_SCD40 bên ngoài repo, chép test_SCD40.ino và bốn file trên vào cùng thư mục. Arduino IDE cần biên dịch cả SCD40Module.cpp. Không chép sketch test vào thư mục firmware/EnvMonitor vì sẽ trùng setup() và loop().

3. Đối chiếu module với sơ đồ ở [mục 2.2](../../docs/Thong_nhat_chung.md). Cấu hình của nhóm dùng SDA GPIO21, SCL GPIO22, 100 kHz, địa chỉ 0x62.
4. Verify, Upload và mở Serial Monitor tại 115200 baud. Với cảm biến hoạt động bình thường, mẫu đầu tiên xuất hiện khoảng 6,5 giây sau begin(), các mẫu tiếp theo cách nhau khoảng 5 giây.

## Đọc kết quả

Ví dụ minh họa định dạng đầu ra, không phải số đo thực tế.

~~~csv
timestamp_ms,raw,filtered,valid
6506,400,400,1
11506,420,410,1
16506,nan,410,0
21506,2200,410,0
26506,500,500,1
~~~

- timestamp_ms là millis() lúc hoàn tất một lần lấy mẫu. Chờ dữ liệu không tạo dòng mới.
- Khi mất kết nối, CRC sai hoặc hết thời gian chờ, raw là nan. Nếu đọc thành công nhưng ngoài ngưỡng của nhóm, giữ nguyên raw, đặt valid bằng 0. Không bỏ qua giá trị CO₂ cao khi xem xét cảnh báo môi trường.
- filtered giữ kết quả hợp lệ cuối khi có lỗi, hoặc nan nếu chưa có mẫu hợp lệ. Không dùng dòng có valid bằng 0 để đánh giá bộ lọc. SMA3 khởi động lại từ mẫu hợp lệ kế tiếp. Hai mẫu đầu mỗi chuỗi dùng số phần tử đang có.
- Sketch chỉ in CSV. Chương trình tích hợp mới in cảnh báo sau 5 mẫu lỗi liên tiếp. Mốc thời gian của CSV tích hợp là thời điểm ghi log, khác với thời điểm thu mẫu.
- Nếu Wire.begin() thất bại, sketch xuất một dòng lỗi mỗi 5 giây. Kiểm tra lại cấu hình bus và khởi động lại board. Nếu bus hoạt động nhưng cảm biến tạm vắng, module tự thử lại.

## Nghiệm thu trên board

- [ ] Ghi phiên bản IDE, board package, thư viện, kết quả Verify và Upload.
- [ ] Lưu ít nhất 10 phút dữ liệu riêng vào data/SCD40_co2.csv. Kiểm tra đủ 4 cột, timestamp tăng và nhịp khoảng 5 giây. Nếu cần đủ 120 mẫu hãy chờ đến khi nhận đủ.
- [ ] Kiểm tra tình huống mất cảm biến và phục hồi bằng thiết bị thử phù hợp. Tắt nguồn trước khi thay đổi dây.
- [ ] Khi có đủ các module, chạy EnvMonitor.ino ít nhất 30 phút. Kiểm tra CSV 10 cột và cảnh báo một lần ở lỗi thứ 5. Dòng log đầu tiên ở giây thứ 5 có thể chưa có CO₂.
- [ ] Đánh giá lọc theo [mục 4.4](../../docs/Thong_nhat_chung.md) trên dữ liệu thực, so sánh ít nhất hai phương pháp và ghi rõ độ trễ.

## Ghi chú triển khai

Module dùng đúng ba hàm công khai theo mục 3.2. begin() dò ACK và lập lịch khởi động. ACK chỉ xác nhận có thiết bị phản hồi tại địa chỉ, chưa xác nhận đã có mẫu. Khi mới bật nguồn, lần dò đầu có thể thất bại. update() vẫn tiếp tục thử. Chỉ chương trình chính khởi tạo Wire và Serial.

Lệnh STOP, START, kiểm tra trạng thái và đọc mẫu dùng hằng lệnh từ [SCD4x 1.1.0](https://github.com/Sensirion/arduino-i2c-scd4x/tree/1.1.0). [Sensirion Core 0.7.3](https://github.com/Sensirion/arduino-core/tree/0.7.3) kiểm tra CRC. Các bước chờ dùng millis(). Từng giao dịch Wire vẫn đồng bộ. Nếu chưa có dữ liệu, module hỏi lại sau 50 ms trong khoảng tối đa xấp xỉ 1 giây sau hạn đo. Hết thời gian chờ hoặc lỗi I2C ba chu kỳ liên tiếp sẽ kích hoạt STOP và START. Bộ đếm này độc lập với ngưỡng cảnh báo của chương trình chính.

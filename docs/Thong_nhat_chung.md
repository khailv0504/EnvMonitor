# QUY ĐỊNH CHUNG CỦA NHÓM – HỆ THỐNG NHÚNG

**Bài tập cuối kỳ – Môn Hệ thống nhúng**  
**Đề tài:** Khảo sát môi trường – đo nhiệt độ, độ ẩm và nồng độ CO₂  
**Phần cứng:** ESP32 + DHT11 (nhiệt độ, độ ẩm) + SCD40 (CO₂)

> Đây là bản Markdown của tài liệu quy định nhóm để đọc trực tiếp trên GitHub. Bản Word được lưu cùng thư mục: [QUY_DINH_CHUNG.docx](./QUY_DINH_CHUNG.docx).

## Mục lục

- [Các quy định bắt buộc](#các-quy-định-bắt-buộc)
- [1. Mục đích và phạm vi](#1-mục-đích-và-phạm-vi)
- [2. Quy định phần cứng và môi trường phát triển](#2-quy-định-phần-cứng-và-môi-trường-phát-triển)
- [3. Cấu trúc module và giao diện lập trình](#3-cấu-trúc-module-và-giao-diện-lập-trình)
- [4. Quy định thu nhận và xử lý dữ liệu](#4-quy-định-thu-nhận-và-xử-lý-dữ-liệu)
- [5. Quy định tích hợp hệ thống](#5-quy-định-tích-hợp-hệ-thống)
- [6. Quy định bàn giao và nghiệm thu](#6-quy-định-bàn-giao-và-nghiệm-thu)
- [Lời nhắc cuối](#lời-nhắc-cuối)

---

## Các quy định bắt buộc

1. Cả nhóm dùng chung đúng một bộ `Config.h` và `SensorData.h` (chân, chu kỳ, ngưỡng, cấu trúc dữ liệu).
2. DHT11 chỉ được thu nhận tại một đầu mối `DHT11Reader`; `TemperatureModule` và `HumidityModule` xử lý hai kênh độc lập. `SCD40Module` xử lý CO₂.
3. `DHT11Reader`, `TemperatureModule`, `HumidityModule` và `SCD40Module` có giao diện `begin()`, `update()`, `getData()` theo Mục 3.2.
4. Dữ liệu kết quả của mỗi thông số luôn gồm 4 trường: `raw`, `filtered`, `timestamp`, `valid`.
5. Đơn vị cố định: nhiệt độ °C, độ ẩm %RH, CO₂ ppm; kiểu số thực `float`.
6. Cấm `delay()` trong `update()`. `DHT11Reader` và `SCD40Module` dùng `millis()` canh chu kỳ; hai module xử lý chỉ xử lý mỗi mẫu DHT11 mới một lần.
7. Chỉ chương trình chính được gọi `Serial.begin()`, `Wire.begin()` và in/ghi dữ liệu. Module không tự làm.
8. Đọc lỗi phải đánh dấu trạng thái không hợp lệ; chương trình không được treo hoặc dừng.
9. Muốn đổi giao diện hay cấu trúc dữ liệu phải được cả nhóm đồng ý trước (xem Mục 5.4).

## 1. Mục đích và phạm vi

### 1.1. Mục đích

- Xây dựng bộ quy ước chung cho cả nhóm để mọi người cùng làm theo một chuẩn.
- Đảm bảo các module được phát triển độc lập (mỗi người một phần) nhưng khi ghép lại vẫn tích hợp được vào hệ thống chính mà không phải viết lại.

### 1.2. Đề tài và phạm vi

- **Đề tài:** Khảo sát môi trường thông qua 3 thông số: nhiệt độ, độ ẩm và nồng độ khí CO₂.
- **Hệ thống:** Vi điều khiển ESP32; cảm biến DHT11 đo nhiệt độ và độ ẩm; cảm biến SCD40 đo nồng độ CO₂.
- **Phạm vi công việc:** Thu nhận dữ liệu → kiểm tra hợp lệ → lọc nhiễu → ghi dữ liệu CSV → vẽ biểu đồ và đánh giá.
- **Chưa bắt buộc:** WiFi/IoT, màn hình hiển thị. Nếu nhóm làm thêm thì vẫn phải tuân thủ Mục 5.

### 1.3. Nguyên tắc cốt lõi

**Bên trong khâu xử lý: TỰ DO. Bên ngoài giao diện: THEO CHUẨN.**

`DHT11Reader` là đầu mối duy nhất giao tiếp với cảm biến DHT11 và chuyển cùng một mẫu dữ liệu thô cho `TemperatureModule` và `HumidityModule`. Hai module được tự chọn thuật toán xử lý riêng, nhưng phải tuân thủ giao diện và cấu trúc dữ liệu chung.

### 1.4. Phân công module

| Thành phần | Nội dung phụ trách | Sản phẩm chính |
|---|---|---|
| `DHT11Reader` | Giao tiếp với DHT11; đọc đồng thời nhiệt độ và độ ẩm theo chu kỳ; lưu mẫu raw dùng chung. | `DHT11Reader.h/.cpp`, sketch test thu nhận |
| `TemperatureModule` | Nhận nhiệt độ raw từ `DHT11Reader`; kiểm tra hợp lệ; lọc nhiễu; lưu kết quả; đánh giá thuật toán. | `TemperatureModule.h/.cpp`, sketch test, CSV nhiệt độ, biểu đồ |
| `HumidityModule` | Nhận độ ẩm raw từ `DHT11Reader`; kiểm tra hợp lệ; lọc nhiễu; lưu kết quả; đánh giá thuật toán. | `HumidityModule.h/.cpp`, sketch test, CSV độ ẩm, biểu đồ |
| `SCD40Module` | Đọc CO₂ qua I2C; kiểm tra hợp lệ; thuật toán lọc; đánh giá lọc. | `SCD40Module.h/.cpp`, sketch test, CSV, biểu đồ |
| Chương trình chính và tích hợp | `EnvMonitor.ino`, `Config.h`, `SensorData.h`; khởi tạo `DHT11Reader` và các module; điều phối, ghép dữ liệu; ghi CSV. | Firmware tích hợp, CSV tích hợp |
| Tài liệu và phân tích | Vẽ biểu đồ, lưu đồ, viết README, tổng hợp kết quả. | Biểu đồ, lưu đồ, README |

*Mỗi file chỉ có một người chịu trách nhiệm chính.*

### 1.5. Thuật ngữ dùng trong tài liệu

| Thuật ngữ | Ý nghĩa |
|---|---|
| Module | Một khối code độc lập thực hiện một nhiệm vụ trong hệ thống (ví dụ `DHT11Reader`, `TemperatureModule`, `HumidityModule` hoặc `SCD40Module`). |
| Raw | Giá trị gốc đọc từ cảm biến, chưa xử lý gì. |
| Filtered | Giá trị sau khi đã qua bộ lọc nhiễu. |
| Valid | Cờ đúng/sai cho biết dữ liệu có dùng được hay không. |
| Timestamp | Thời điểm đo, tính bằng mili-giây kể từ lúc ESP32 khởi động (`millis()`). |

## 2. Quy định phần cứng và môi trường phát triển

### 2.1. Bảng thông số phần cứng

| Thành phần | Thông số chính | Ghi chú thống nhất |
|---|---|---|
| Vi điều khiển | ESP32 DevKit (ESP32-WROOM-32); logic 3,3 V; nạp qua USB. | — |
| DHT11 | Nhiệt độ: 0–50 °C, sai số ±2 °C. Độ ẩm: 20–90 %RH, sai số ±5 %RH. Độ phân giải 1 °C và 1 %RH (số nguyên). | Giao tiếp 1 dây (digital), không phải I2C. Chu kỳ đọc tối thiểu 1 s; dùng 2 s cho an toàn. |
| SCD40 | CO₂: dải đo chính xác khoảng 400–2000 ppm (xem datasheet). Giao tiếp I2C, địa chỉ `0x62`. | Đo định kỳ chuẩn, ra mẫu mới khoảng 5 s một lần. Có đo thêm nhiệt độ, độ ẩm nhưng chỉ dùng để đối chiếu. |
| Điện áp | Tất cả cấp 3,3 V từ chân 3V3 của ESP32. | Không đưa 5 V vào chân tín hiệu của ESP32. |

### 2.2. Bảng nối chân

| Cảm biến | Chân cảm biến | Chân ESP32 | Ghi chú |
|---|---|---|---|
| DHT11 | VCC | 3V3 | — |
| DHT11 | DATA | GPIO4 | Cần điện trở kéo lên 10 kΩ giữa DATA và VCC (module 3 chân thường đã gắn sẵn). |
| DHT11 | GND | GND | — |
| SCD40 | VCC | 3V3 | — |
| SCD40 | SDA | GPIO21 | Bus I2C của ESP32. |
| SCD40 | SCL | GPIO22 | I2C được cấu hình 100 kHz trong `Config.h`. |
| SCD40 | GND | GND | — |

### 2.3. Môi trường phát triển

| Hạng mục | Quy định chung | Phiên bản nhóm chốt |
|---|---|---|
| IDE | Arduino IDE 2.x | Điền phiên bản thực tế khi chốt |
| Ngôn ngữ | C++ (Arduino framework cho ESP32) | — |
| Board package | `esp32` của Espressif Systems; chọn board ESP32 Dev Module | Điền phiên bản thực tế khi chốt |
| Thư viện DHT11 | `DHT sensor library` (Adafruit) và `Adafruit Unified Sensor` | Điền phiên bản thực tế khi chốt |
| Thư viện SCD40 | `Sensirion I2C SCD4x` (kèm `Sensirion Core`) | Điền phiên bản thực tế khi chốt |
| Tốc độ Serial | 115200 baud | — |
| Quản lý mã nguồn | Git/GitHub: mỗi module một nhánh riêng, gộp vào nhánh chính sau khi qua checklist (Mục 5.4). | — |

**Quy tắc:** Cả nhóm cài cùng phiên bản board package và thư viện. Khác phiên bản có thể làm hàm đổi tên hoặc đổi cách dùng, khiến code của người này không chạy trên máy người kia. Phiên bản cuối cùng phải được ghi vào README.md.

### 2.4. Đơn vị và kiểu dữ liệu

| Thông số | Tên trong code | Đơn vị | Kiểu | Lấy từ | Làm tròn khi in/ghi CSV |
|---|---|---|---|---|---|
| Nhiệt độ | `temperature` | °C | `float` | DHT11 | 1 chữ số thập phân |
| Độ ẩm | `humidity` | %RH | `float` | DHT11 | 1 chữ số thập phân |
| CO₂ | `co2` | ppm | `float` | SCD40 | Số nguyên |

## 3. Cấu trúc module và giao diện lập trình

### 3.1. Cấu trúc thư mục

Cả nhóm dùng chung một cấu trúc thư mục trong một kho Git duy nhất:

```text
EnvMonitor/                         # Thư mục gốc của dự án
├── README.md                       # README tổng quan của kho mã nguồn
├── firmware/                       # Code chạy trên ESP32
│   └── EnvMonitor/                 # Sketch chính (tên thư mục = tên file .ino)
│       ├── EnvMonitor.ino          # Chương trình chính
│       ├── Config.h                # Chân GPIO, chu kỳ, ngưỡng, baud, cấu hình chung
│       ├── SensorData.h            # Struct dữ liệu dùng chung
│       ├── DHT11Reader.h/.cpp      # Đầu mối thu nhận DHT11
│       ├── TemperatureModule.h/.cpp # Kênh xử lý nhiệt độ
│       ├── HumidityModule.h/.cpp   # Kênh xử lý độ ẩm
│       └── SCD40Module.h/.cpp      # Module xử lý CO₂
├── tests/
│   ├── test_dht11_reader/          # Test thu nhận dữ liệu DHT11
│   ├── test_temperature/            # Test kênh nhiệt độ
│   ├── test_humidity/               # Test kênh độ ẩm
│   └── test_SCD40/                  # Test SCD40
├── data/                            # File CSV
├── figures/                         # Biểu đồ PNG
└── docs/                            # Quy định, lưu đồ, sơ đồ và báo cáo
```

Khi mở `EnvMonitor.ino` bằng Arduino IDE, các file `.h` và `.cpp` cùng thư mục sẽ được biên dịch theo. `Config.h` chứa cấu hình chung; `SensorData.h` định nghĩa kiểu dữ liệu trao đổi giữa các thành phần.

Một người phụ trách tích hợp sẽ tạo và chốt `Config.h`, `SensorData.h` cùng giao diện `DHT11Reader`; cả nhóm phải đọc và đồng ý trước khi sử dụng. Người phụ trách `TemperatureModule` và `HumidityModule` lấy `SensorData.h` cùng mẫu giao diện đã chốt để viết hai kênh xử lý độc lập. `DHT11Reader` là đầu mối thu nhận chung; `SCD40Module` được phát triển riêng.

### 3.2. Giao diện các hàm: `begin()`, `update()`, `getData()`

Mọi module bắt buộc có đủ ba hàm giao tiếp công khai, đúng tên và đúng kiểu theo quy định dưới đây:

| Hàm | Kiểu trả về | Khi nào gọi và làm gì | Điều cấm |
|---|---|---|---|
| `begin()` | `bool` | Gọi một lần trong `setup()`. `DHT11Reader` và `SCD40Module` khởi tạo cảm biến; `TemperatureModule` và `HumidityModule` khởi tạo trạng thái/bộ lọc. Trả `true` nếu khởi tạo thành công. | Gọi `Wire.begin()` hoặc `Serial.begin()` trong module. Chờ quá 1000 ms. |
| `update()` | `void` | `DHT11Reader`/`SCD40Module`: `update()` không tham số, tự canh chu kỳ bằng `millis()`. `TemperatureModule`/`HumidityModule`: `update(const DHT11RawData& sample)`, xử lý mỗi timestamp mới một lần. | Dùng `delay()` hoặc vòng `while` chờ cảm biến. In dữ liệu ra Serial. Đọc DHT11 riêng trong `TemperatureModule`/`HumidityModule`. |
| `getData()` | Tùy module | `DHT11Reader` trả `DHT11RawData`; `TemperatureModule` và `HumidityModule` trả `Measurement`; `SCD40Module` trả `SCD40Data`. Luôn trả bản sao dữ liệu mới nhất. | Đọc cảm biến hoặc làm thay đổi dữ liệu. |

Các module có đúng ba hàm giao tiếp công khai. Riêng hai module xử lý nhiệt độ và độ ẩm nhận mẫu raw qua tham số `update(const DHT11RawData& sample)`.

**Mẫu giao diện `DHT11Reader.h`:**

```cpp
class DHT11Reader {
public:
    bool begin();
    void update();
    DHT11RawData getData() const;
};
```

**Mẫu giao diện `TemperatureModule.h`:**

```cpp
class TemperatureModule {
public:
    bool begin();
    void update(const DHT11RawData& sample);
    Measurement getData() const;
};
```

**Mẫu giao diện `HumidityModule.h`:**

```cpp
class HumidityModule {
public:
    bool begin();
    void update(const DHT11RawData& sample);
    Measurement getData() const;
};
```

**Mẫu giao diện `SCD40Module.h`:**

```cpp
class SCD40Module {
public:
    bool begin();
    void update();
    SCD40Data getData() const;
};
```

### 3.3. Cấu trúc dữ liệu trả về

Mỗi thông số kết quả (nhiệt độ, độ ẩm hoặc CO₂) được lưu trong một struct `Measurement` gồm 4 trường:

| Trường | Kiểu | Ý nghĩa |
|---|---|---|
| `raw` | `float` | Giá trị gốc từ cảm biến. Không bao giờ được sửa sau khi đọc. |
| `filtered` | `float` | Giá trị sau khi lọc, tính từ `raw`. |
| `timestamp` | `uint32_t` | Thời điểm đo, lấy từ `millis()` (đơn vị ms). |
| `valid` | `bool` | `true` = dữ liệu dùng được; `false` = lỗi hoặc chưa có dữ liệu. |

`SensorData.h` chứa kiểu dữ liệu truyền từ `DHT11Reader` sang hai kênh xử lý và kiểu dữ liệu kết quả trả về cho chương trình chính. File do người phụ trách tích hợp quản lý; cả nhóm dùng chung, không tự ý sửa.

- `DHT11Reader` chỉ ghi vào `DHT11RawData`.
- `TemperatureModule` và `HumidityModule` đọc cùng một mẫu (theo timestamp), nhưng tự kiểm tra ngưỡng, lọc và lưu `Measurement` riêng.
- Chương trình chính lấy một `Measurement` từ mỗi kênh để ghi CSV.
- `SCD40Module` lưu `SCD40Data`, gồm CO₂ và hai thông số nhiệt độ/độ ẩm tham khảo.

File triển khai hiện hành: [`SensorData.h`](../firmware/EnvMonitor/SensorData.h).

### 3.4. Quy tắc đặt tên

| Đối tượng | Quy tắc | Ví dụ |
|---|---|---|
| Tên lớp, struct | PascalCase (viết hoa chữ đầu mỗi từ) | `DHT11Reader`, `TemperatureModule`, `HumidityModule`, `Measurement` |
| Tên hàm | camelCase (chữ đầu viết thường) | `getData`, `applyFilter` |
| Biến cục bộ, tham số | camelCase | `rawValue`, `intervalMs` |
| Biến thành viên (private) | camelCase và thêm dấu `_` ở cuối | `lastReadMs_`, `data_` |
| Hằng số | VIẾT_HOA_GẠCH_DƯỚI | `DHT11_PIN`, `DHT11_INTERVAL_MS`, `SCD40_INTERVAL_MS` |
| Tên file | Trùng tên lớp | `DHT11Reader.h/.cpp`, `TemperatureModule.h/.cpp` |
| Biến thời gian | Thêm hậu tố `Ms` (mili-giây) | `lastReadMs_`, `lastProcessedTimestampMs_` |
| Chú thích trong code | Viết tiếng Việt, file lưu mã UTF-8 | `// kiểm tra dữ liệu hợp lệ` |
| Nội dung in ra Serial | Tiếng Việt không dấu (tránh lỗi font) | `[ERR] DHT11 doc loi` |

## 4. Quy định thu nhận và xử lý dữ liệu

### 4.1. Thu nhận, lưu trữ và cập nhật dữ liệu

`DHT11Reader` và `SCD40Module` tự quản lý chu kỳ thu nhận bằng `millis()`, vì hai cảm biến có tốc độ khác nhau. `TemperatureModule` và `HumidityModule` không đọc cảm biến; hai module xử lý mỗi mẫu DHT11 mới đúng một lần.

| Thành phần | Chu kỳ | Lý do |
|---|---:|---|
| `DHT11Reader` | 2000 ms (2 s) | Đọc đồng thời nhiệt độ và độ ẩm từ DHT11; cảm biến cần tối thiểu 1 s giữa hai lần đọc. |
| `TemperatureModule` | Khi có mẫu DHT11 mới | Không tự đọc cảm biến hoặc đặt chu kỳ riêng; xử lý nhiệt độ từ mẫu `DHT11RawData`. |
| `HumidityModule` | Khi có mẫu DHT11 mới | Không tự đọc cảm biến hoặc đặt chu kỳ riêng; xử lý độ ẩm từ cùng mẫu `DHT11RawData`. |
| `SCD40Module` | 5000 ms (5 s) | SCD40 ở chế độ đo định kỳ chuẩn cho mẫu mới khoảng 5 s một lần. |
| Ghi log (chương trình chính) | 5000 ms (5 s) | Mỗi dòng CSV tổng hợp dữ liệu mới nhất của ba thông số. |

**Lưu trữ và cập nhật:**

- `DHT11Reader` lưu mẫu raw mới nhất; `TemperatureModule` và `HumidityModule` lưu `Measurement` đã xử lý của từng kênh; `SCD40Module` lưu `SCD40Data`. Chương trình chính chỉ lấy bản sao qua `getData()`.
- `DHT11Reader` chỉ cập nhật mẫu raw khi đến chu kỳ đọc; hai module xử lý chỉ cập nhật `Measurement` khi nhận mẫu mới; `SCD40Module` tự cập nhật dữ liệu của mình. Không thành phần nào khác được sửa trực tiếp dữ liệu nội bộ.

**Ghi dữ liệu CSV:** ESP32 in từng dòng CSV ra Serial (115200 baud); máy tính lưu lại thành file `.csv` bằng PuTTY, CoolTerm hoặc một script Python đọc cổng COM.

Định dạng CSV tích hợp do chương trình chính ghi:

```csv
timestamp_ms,temp_raw,temp_filt,temp_valid,hum_raw,hum_filt,hum_valid,co2_raw,co2_filt,co2_valid
5000,28.0,28.0,1,65.0,65.0,1,812,812,1
10000,28.0,28.0,1,66.0,65.2,1,835,821,1
15000,nan,28.0,0,66.0,65.4,1,850,830,1
```

Quy định CSV:

- Dòng tiêu đề trong file CSV là một dòng duy nhất.
- Cột cách nhau bằng dấu phẩy; số thập phân dùng dấu chấm; `valid` ghi `1` (đúng) hoặc `0` (sai).
- Khi đọc lỗi, `raw` ghi `nan`, còn `filtered` giữ giá trị hợp lệ gần nhất (xem Mục 4.3).
- File CSV riêng dùng để đánh giá thuật toán lọc có 4 cột: `timestamp_ms,raw,filtered,valid`; mỗi thông số một file.

### 4.2. Kiểm tra dữ liệu hợp lệ và xử lý lỗi

Sau mỗi lần thu nhận, các kênh xử lý kiểm tra tính hợp lệ độc lập. Nếu một điều kiện sai thì `Measurement.valid = false`; lỗi giao tiếp/checksum của `DHT11Reader` làm cả hai kênh DHT11 không hợp lệ ở mẫu tương ứng.

| Thông số | Điều kiện hợp lệ | Lý do |
|---|---|---|
| Nhiệt độ (DHT11) | Không phải NaN và nằm trong 0–50 °C | Dải đo theo datasheet của DHT11. |
| Độ ẩm (DHT11) | Không phải NaN và nằm trong 20–90 %RH | Dải đo theo datasheet của DHT11. |
| CO₂ (SCD40) | Cảm biến báo có mẫu mới và `0 < CO₂ ≤ 2000 ppm` | Sau khi cấp điện, SCD40 cần khoảng 5 s mới có mẫu đầu tiên; giá trị 0 nghĩa là chưa có mẫu thật. |
| Nhiệt độ, độ ẩm (SCD40, tham khảo) | Không phải NaN | Chỉ để đối chiếu nên không cần ngưỡng chặt. |

**Quy tắc xử lý lỗi (bắt buộc):**

1. Lỗi đọc/checksum tại `DHT11Reader`: `readValid = false`, hai giá trị raw = `NaN`; `TemperatureModule` và `HumidityModule` đặt `valid = false` và giữ nguyên filtered cũ. Nếu chỉ một giá trị ngoài ngưỡng, chỉ kênh tương ứng không hợp lệ; kênh còn lại vẫn được xử lý nếu hợp lệ.
2. Theo dõi số mẫu lỗi liên tiếp theo từng luồng: lỗi đọc DHT11, lỗi kênh nhiệt độ, lỗi kênh độ ẩm và lỗi SCD40. Khi đạt 5 lần, chương trình chính in một dòng cảnh báo bắt đầu bằng `[ERR]`, không in lặp mỗi vòng `loop()`.
3. Khi một luồng đọc/xử lý thành công trở lại: đặt `valid = true` cho thông số tương ứng và đưa bộ đếm lỗi của luồng đó về 0.
4. Không để chương trình dừng, treo hoặc tự khởi động lại vì lỗi cảm biến. Các module tiếp tục thử đọc/xử lý mẫu mới; lỗi của một kênh không được làm dừng kênh còn lại.
5. Dữ liệu có `valid = false` không được dùng để tính toán hoặc vẽ biểu đồ kết quả chính.

### 4.3. Dữ liệu trước và sau lọc

- `raw` là dữ liệu gốc, được lưu nguyên bản, không bao giờ bị ghi đè. Nhờ vậy luôn có thể so sánh trước và sau lọc.
- `filtered` luôn được tính từ `raw` bởi bộ lọc của module.
- Chỉ lọc khi dữ liệu hợp lệ. Mẫu lỗi không được đưa vào bộ lọc (tránh làm sai lệch kết quả).
- Cả `raw` và `filtered` đều phải được ghi vào CSV, để vẽ biểu đồ so sánh hai đường.

### 4.4. Thuật toán lọc và đánh giá

Mỗi kênh xử lý (`TemperatureModule`, `HumidityModule` và `SCD40Module`) được tự chọn thuật toán lọc phù hợp, nhưng phải có kết quả đánh giá chứng minh lựa chọn đó. `DHT11Reader` chỉ thu nhận dữ liệu, không thực hiện lọc.

| Module/kênh | Thuật toán gợi ý (nên thử tối thiểu 2) | Lưu ý |
|---|---|---|
| Kênh nhiệt độ | Trung bình trượt (N = 5), lọc trung vị (median, N = 5), lọc EMA. | Nhiệt độ DHT11 có độ phân giải 1 °C; so sánh mức dao động và độ trễ của từng bộ lọc. |
| Kênh độ ẩm | Trung bình trượt (N = 5), lọc trung vị (median, N = 5), lọc EMA. | Độ ẩm được xử lý độc lập; đánh giá khả năng làm mượt và độ trễ riêng. |
| `SCD40Module` | Lọc EMA (α khoảng 0,2–0,4), trung bình trượt (N = 3–5). | Mẫu đến mỗi 5 s nên N càng lớn thì độ trễ càng lớn (N = 5 nghĩa là khoảng 25 s). |

**Cách đánh giá (mỗi người phụ trách một kênh xử lý thực hiện cho kênh của mình):**

1. **Đo nhiễu:** Để cảm biến ở môi trường ổn định, ghi ít nhất 10 phút (hoặc ≥ 300 mẫu). Tính độ lệch chuẩn σ của raw và filtered.
2. **Đo độ trễ:** Tạo một thay đổi đột ngột (ví dụ thở nhẹ vào cảm biến hoặc đưa tay che). Đo thời gian để filtered đạt khoảng 90% giá trị cuối.
3. So sánh các thuật toán đã thử trong bảng mẫu bên dưới, rồi nêu lý do chọn thuật toán cuối cùng.
4. Vẽ biểu đồ raw và filtered cùng một hình (xem Mục 6).

**Công thức giảm nhiễu:**

\[
\text{Giảm nhiễu (\%)} = \frac{\sigma_{raw} - \sigma_{filtered}}{\sigma_{raw}} \times 100
\]

**Lưu ý đặc biệt:** Những phương pháp trên là gợi ý. Mỗi người phải tự phân tích tính chất của tín hiệu thu thập được, đặc trưng của tín hiệu trên miền thời gian/tần số, từ đó đưa ra lập luận chặt chẽ về việc lựa chọn phương pháp xử lý tín hiệu.

**Bảng kết quả đánh giá** (TemperatureModule, HumidityModule và SCD40Module điền riêng bảng này trong README):

| Thuật toán | Tham số | σ trước lọc | σ sau lọc | Giảm nhiễu (%) | Độ trễ (s) | Nhận xét |
|---|---|---:|---:|---:|---:|---|
| Thuật toán 1 | | | | | | |
| Thuật toán 2 | | | | | | |
| **Chọn** | | | | | | Lý do chọn: … |

### 4.5. Sơ đồ quy trình thu nhận và xử lý dữ liệu

**Hình 1. Quy trình DHT11Reader thu nhận đồng thời hai thông số và chuyển cùng một mẫu raw cho hai kênh xử lý độc lập.**

![Quy trình thu nhận và xử lý dữ liệu DHT11](./images/dht11_acquisition_flow.png)

**Hình 2. Quy trình thu nhận và xử lý dữ liệu trong hàm update().**

![Quy trình update của module](./images/module_update_flow.png)

`SCD40Module` vẫn tự thực hiện chu trình đọc → kiểm tra → lọc → lưu theo chu kỳ riêng.

## 5. Quy định tích hợp hệ thống

Phần này áp dụng sau khi các module cảm biến đã hoàn thành và qua test riêng.

### 5.1. Phân định chức năng của từng thành phần

| Thành phần | Được làm (chịu trách nhiệm) | KHÔNG được làm |
|---|---|---|
| `DHT11Reader` | Khởi tạo và đọc DHT11; thu nhận đồng thời nhiệt độ, độ ẩm; lưu `DHT11RawData`. | Tự lọc nhiệt độ/độ ẩm; gọi `Serial.begin()`/`Wire.begin()`; dùng `delay()`; in Serial. |
| Kênh nhiệt độ | Nhận `DHT11RawData`; kiểm tra ngưỡng nhiệt độ; lọc; lưu `Measurement` nhiệt độ. | Đọc DHT11; thay đổi dữ liệu của `HumidityModule`; dùng `delay()`; in Serial. |
| Kênh độ ẩm | Nhận `DHT11RawData`; kiểm tra ngưỡng độ ẩm; lọc; lưu `Measurement` độ ẩm. | Đọc DHT11; thay đổi dữ liệu của `TemperatureModule`; dùng `delay()`; in Serial. |
| `SCD40Module` | Điều khiển SCD40 qua I2C; kiểm tra hợp lệ; lọc; lưu `SCD40Data`. | Gọi `Wire.begin()`; dùng `delay()` chờ 5 s; in Serial; đụng vào dữ liệu module khác. |
| `EnvMonitor.ino` | Khởi tạo Serial/Wire; gọi `begin()`, `update()`, `getData()`; chuyển mẫu `DHT11RawData` cho hai kênh; ghi CSV và in cảnh báo. | Chứa code đọc cảm biến hoặc thuật toán lọc; dùng `delay()` trong `loop()`. |
| `Config.h`, `SensorData.h` | Là nơi duy nhất chứa cấu hình chung và cấu trúc dữ liệu dùng chung. | Bị sửa khi chưa được cả nhóm đồng ý. |

### 5.2. Sử dụng chung bus I2C

- Chỉ SCD40 dùng I2C (SDA = GPIO21, SCL = GPIO22). DHT11 không dùng I2C mà dùng GPIO4 riêng; chỉ `DHT11Reader` được phép giao tiếp/đọc cảm biến DHT11. `TemperatureModule` và `HumidityModule` không truy cập GPIO4.
- Chỉ chương trình chính gọi `Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN, I2C_FREQUENCY_HZ)`, đúng một lần trong `setup()`, và gọi trước `scd40.begin()`. Module chỉ dùng đối tượng `Wire` có sẵn.
- Tần số I2C được cấu hình tập trung trong `Config.h` ở mức 100 kHz.
- Nếu có gắn thêm thiết bị I2C khác (ví dụ màn hình OLED), thiết bị đó dùng chung hai dây SDA/SCL nhưng phải có địa chỉ khác (SCD40 là `0x62`) và phải được ghi vào bảng ở Mục 2.

### 5.3. Trách nhiệm của chương trình chính

Thứ tự trong chương trình chính luôn như sau:

1. **`setup()`:** `Serial.begin()` → `Wire.begin()` → `dhtReader.begin()` → `temperature.begin()` → `humidity.begin()` → `scd40.begin()` → in dòng tiêu đề CSV.
2. **`loop()`:** Gọi `dhtReader.update()`; lấy mẫu bằng `dhtReader.getData()`; truyền mẫu cho `temperature.update(sample)` và `humidity.update(sample)`; gọi `scd40.update()`. Tất cả đều không chờ.
3. Mỗi 5 s (`LOG_INTERVAL_MS`): gọi `getData()` của `TemperatureModule`, `HumidityModule` và `SCD40Module`; ghép thành một dòng CSV và in ra Serial.
4. Nếu `begin()` của một thành phần trả `false`: in `[ERR]` nhưng vẫn chạy tiếp; lỗi của một thành phần không làm dừng các thành phần còn lại.

Các file triển khai trong kho mã nguồn:

- [EnvMonitor.ino](../firmware/EnvMonitor/EnvMonitor.ino)
- [Config.h](../firmware/EnvMonitor/Config.h)
- [SensorData.h](../firmware/EnvMonitor/SensorData.h)

### 5.4. Quy trình tích hợp và checklist

| Bước | Việc cần làm | Điều kiện để qua bước |
|---:|---|---|
| 1 | Chốt giao diện | Cả nhóm đã đọc và đồng ý `Config.h`, `SensorData.h`, `DHT11RawData` và giao diện bốn thành phần (v1.0). |
| 2 | Phát triển và test riêng `DHT11Reader`, `TemperatureModule`, `HumidityModule` và `SCD40Module` bằng sketch trong `tests/`. | Biên dịch không lỗi. `DHT11Reader` đọc đồng thời hai thông số; hai kênh xử lý nhận cùng mẫu nhưng cho kết quả độc lập. Mỗi kênh có CSV 4 cột; chạy ≥ 10 phút không treo; kiểm tra lỗi và phục hồi. |
| 3 | Ghép `DHT11Reader`, hai kênh xử lý và `SCD40Module` vào `EnvMonitor.ino`. | Biên dịch không lỗi; các thành phần cùng chạy; lỗi hoặc dữ liệu của một kênh không làm ảnh hưởng kênh còn lại. |
| 4 | Test tích hợp | Chạy liên tục ≥ 30 phút, không treo và không tự reset. CSV có đủ dòng (30 phút khoảng 360 dòng). Rút DHT11: cả hai kênh DHT11 `valid = 0`; nếu một giá trị ngoài ngưỡng thì chỉ kênh tương ứng `valid = 0`. Rút SCD40: CO₂ `valid = 0`. |
| 5 | Thu thập dữ liệu chính thức và vẽ biểu đồ | Có CSV riêng cho nhiệt độ, độ ẩm, CO₂; CSV tích hợp và biểu đồ theo Mục 6. |

### 5.5. Sơ đồ kiến trúc tích hợp

![Kiến trúc tích hợp các thành phần trên ESP32](./images/system_architecture.png)

Sơ đồ thể hiện `EnvMonitor.ino` là chương trình chính; `DHT11Reader` đọc DHT11 một lần mỗi 2 giây và chuyển mẫu raw cho hai kênh xử lý độc lập; `SCD40Module` đọc CO₂ qua I2C; chương trình chính tổng hợp dữ liệu và gửi CSV qua Serial USB đến máy tính.

## 6. Quy định bàn giao và nghiệm thu

### 6.1. Các sản phẩm cần bàn giao

| STT | Sản phẩm | Yêu cầu | Thư mục và định dạng |
|---:|---|---|---|
| 1 | Source code | Toàn bộ code firmware và sketch test: `DHT11Reader`, `TemperatureModule`, `HumidityModule`, `SCD40Module` và `EnvMonitor`. Có chú thích tiếng Việt; biên dịch được, đúng cấu trúc tại Mục 3.1. | `firmware/`, `tests/` (`.ino`, `.h`, `.cpp`) |
| 2 | Dữ liệu CSV | Dữ liệu raw và filtered. Mỗi thông số một file: `dht11_temp.csv`, `dht11_hum.csv`, `SCD40_co2.csv` (4 cột). Tích hợp: `integrated.csv` (10 cột, đúng Mục 4.1). | `data/` (`.csv`) |
| 3 | Biểu đồ | Tối thiểu 3 biểu đồ so sánh raw và filtered cho nhiệt độ, độ ẩm, CO₂. Một biểu đồ 3 thông số theo thời gian (từ `integrated.csv`). Nên có biểu đồ so sánh các thuật toán lọc đã thử. Mỗi biểu đồ có tiêu đề, trục có đơn vị và chú thích. | `figures/` (`.png`) |
| 4 | Lưu đồ thuật toán | Lưu đồ `DHT11Reader` (thu nhận chung); lưu đồ `TemperatureModule` và `HumidityModule` (xử lý riêng); lưu đồ `SCD40Module`; lưu đồ chương trình chính; lưu đồ thuật toán lọc đã chọn. | `docs/` (`.png` hoặc `.pdf`) |
| 5 | README | Giới thiệu đề tài và phần cứng, sơ đồ nối chân; phiên bản IDE, board, thư viện; cách nạp và chạy; cách thu CSV; bảng kết quả đánh giá lọc; danh sách thành viên và phần việc. | `README.md` |

### 6.2. Quy ước đặt tên file dữ liệu và biểu đồ

- Không dùng dấu tiếng Việt, không dùng khoảng trắng trong tên file.
- Biểu đồ: `<thong_so>_raw_vs_filtered.png`, ví dụ `temp_raw_vs_filtered.png`, `humidity_raw_vs_filtered.png`, `co2_raw_vs_filtered.png`, `all_parameters.png`.
- Nếu có nhiều lần đo, thêm ngày vào cuối tên: `integrated_20261212.csv`.

### 6.3. Tiêu chí nghiệm thu

Sản phẩm được coi là đạt khi thỏa tất cả các mục sau (nhóm tự kiểm tra trước khi nộp):

| Hạng mục | Tiêu chí đạt |
|---|---|
| Biên dịch | Biên dịch và nạp thành công trên ESP32, không có lỗi. |
| Giao diện | `DHT11Reader`, `TemperatureModule`, `HumidityModule` và `SCD40Module` có đủ `begin()`, `update()`, `getData()` theo đúng giao diện; dữ liệu kết quả mỗi thông số có `raw`, `filtered`, `timestamp`, `valid`. |
| Không chặn | Không có `delay()` trong `update()` và trong `loop()`. |
| Chạy ổn định | Chạy liên tục ≥ 30 phút không treo, không tự reset. |
| Xử lý lỗi | Rút DHT11: cả hai kênh nhiệt độ và độ ẩm không hợp lệ nhưng chương trình vẫn chạy; nếu chỉ một giá trị ngoài ngưỡng thì chỉ kênh đó không hợp lệ. Rút SCD40: CO₂ không hợp lệ. Cắm lại thì tự phục hồi. |
| Dữ liệu | Có CSV riêng cho nhiệt độ, độ ẩm, CO₂ và CSV tích hợp, đúng định dạng. |
| Đánh giá lọc | `TemperatureModule`, `HumidityModule` và `SCD40Module`: mỗi kênh đánh giá ít nhất 2 thuật toán và giải thích lý do chọn. |
| Biểu đồ | Đủ biểu đồ theo Mục 6.1, có tiêu đề, đơn vị, chú thích. |
| Lưu đồ | Đủ lưu đồ `DHT11Reader`, `TemperatureModule`, `HumidityModule`, `SCD40Module` và chương trình chính. |
| README | Đủ nội dung theo Mục 6.1; người ngoài nhóm làm theo được. |

## Lời nhắc cuối

Nếu mọi người tuân thủ đúng giao diện `begin()`, `update()`, `getData()`, cấu trúc `Measurement` và quy tắc không dùng `delay()`, đồng thời `DHT11Reader` chỉ đọc một lần rồi chuyển cùng mẫu raw cho `TemperatureModule` và `HumidityModule` xử lý độc lập, thì các phần code riêng vẫn có thể tích hợp thống nhất.

**Hãy ghép thử sớm ngay khi `DHT11Reader` và từng kênh xử lý đã chạy được, đừng chờ đến cuối.**

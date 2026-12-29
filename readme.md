# 2048

| Thông tin | Nội dung |
| --- | --- |
| Học phần | IT4210 |
| Giảng viên hướng dẫn | Thầy Nguyễn Đức Tiến |
| Nền tảng | STM32F429I-DISCOVERY |

## 1. Giới thiệu project

Project 2048 xây dựng trò chơi ghép số trên vi điều khiển STM32F429, sử dụng màn hình LCD cảm ứng tích hợp và joystick analog để điều khiển. Người chơi di chuyển các ô số trên bàn cờ 4 × 4, gộp hai ô có cùng giá trị, tích lũy điểm và hướng tới ô số 2048.

Mục tiêu của project là vận dụng kiến thức hệ thống nhúng, lập trình C/C++, giao tiếp ngoại vi, xử lý tín hiệu và thiết kế giao diện đồ họa để xây dựng một ứng dụng tương tác hoàn chỉnh trên phần cứng thực tế.

## 2. Phần cứng và công cụ phát triển

- Kit STM32F429I-DISCOVERY, CPU 180 MHz, màn hình LCD cảm ứng 240 × 320 pixel, SDRAM ngoài.
- Joystick analog, breadboard và dây kết nối.
- STM32CubeMX 6.19.0, STM32CubeIDE 2.0.0, TouchGFX 4.27.0, FreeRTOS.

### Kết nối joystick

| Chân joystick | Chân STM32 | Chức năng |
| --- | --- | --- |
| VCC | 3V3 | Cấp nguồn |
| GND | GND | Nối mass |
| VRx | PA0 (ADC1_IN0) | Đọc tín hiệu analog trục X |
| VRy | PA5 (ADC1_IN5) | Đọc tín hiệu analog trục Y |
| SW | Không kết nối | Nút nhấn joystick |

ADC1 hoạt động ở chế độ quét hai kênh với độ phân giải 12 bit. DMA2 Stream 0 ở chế độ Circular liên tục cập nhật hai giá trị ADC vào RAM. Phần mềm sử dụng vùng chết (dead zone) và ngưỡng kích hoạt để nhận biết hướng gạt, chống nhiễu và chỉ thực hiện một lượt sau mỗi lần gạt joystick.

## 3. Kiến trúc phần mềm

Ứng dụng được tổ chức theo mô hình Model–View–Presenter (MVP) của TouchGFX. FreeRTOS quản lý luồng chạy, trong đó GUI Task xử lý sự kiện cảm ứng, đọc dữ liệu joystick, cập nhật logic game và giao diện.

```mermaid
flowchart TD
    A[Joystick] --> B[ADC1 + DMA2]
    B --> C[Model]
    C <--> D[GameLogic]
    C <--> E[Presenter]
    E <--> F[View]
    F --> G[TouchGFX / LCD]
```

| Thành phần | Nhiệm vụ |
| --- | --- |
| Firmware | Khởi tạo ngoại vi, đọc tín hiệu joystick bằng ADC/DMA |
| GameLogic | Xử lý di chuyển, gộp số, sinh ô, tính điểm, Undo và kiểm tra kết thúc ván |
| Model | Quản lý trạng thái ván chơi, điều phối dữ liệu và lưu bảng xếp hạng |
| Presenter | Trao đổi dữ liệu và sự kiện giữa Model và View |
| View | Hiển thị bàn cờ, điểm số và xử lý tương tác giao diện |

## 4. Chức năng và kết quả thực hiện

- Bàn cờ 4 × 4, điều khiển theo bốn hướng bằng joystick.
- Dồn và gộp các ô cùng giá trị, sinh ô mới sau mỗi nước đi hợp lệ.
- Hiển thị điểm hiện tại, điểm cao nhất và tối đa 3 lượt Undo mỗi ván.
- Xác nhận kết thúc ván, tiếp tục chơi hoặc bắt đầu ván mới.
- Bảng xếp hạng 5 điểm cao nhất trong phiên hoạt động, lưu trong RAM.

Project đã được nạp và chạy trên kit STM32F429I-DISCOVERY. Các ảnh dưới đây minh họa giao diện và mạch thực tế.

| Màn hình chính | Hướng dẫn chơi | Màn hình chơi game |
| :---: | :---: | :---: |
| <img src="docs/images/startmenu.jpg" width="220" alt="Màn hình chính trên board STM32"> | <img src="docs/images/howtoplay.jpg" width="220" alt="Màn hình hướng dẫn chơi"> | <img src="docs/images/gameplay.jpg" width="220" alt="Bàn cờ 2048 và joystick"> |

| Xác nhận kết thúc | Kết quả ván chơi | Bảng xếp hạng |
| :---: | :---: | :---: |
| <img src="docs/images/quitmenu.jpg" width="220" alt="Màn hình xác nhận kết thúc ván"> | <img src="docs/images/gameovermenu.jpg" width="220" alt="Màn hình kết quả ván chơi"> | <img src="docs/images/topscores.jpg" width="220" alt="Màn hình bảng xếp hạng"> |

## 5. Phân công công việc

| Thành viên | MSSV | Công việc phụ trách |
| --- | --- | --- |
| Trần Lê Ngọc Tâm | 202416346 | Lắp ráp mạch, cấu hình firmware và các ngoại vi, thiết lập luồng thu nhận và xử lý tín hiệu joystick. |
| Nguyễn Công Vinh | 202400083 | Xây dựng thuật toán và logic trò chơi, xử lý các quy tắc di chuyển, gộp ô và tính điểm. |
| Hoàng Thế Hiếu | 202400043 | Xây dựng các lớp View và Presenter, tích hợp dữ liệu game với giao diện và xử lý sự kiện tương tác. |
| Phạm Văn Sâm | 202400114 | Thiết kế giao diện đồ họa, bố trí widget và thiết lập tương tác giữa các màn hình bằng TouchGFX Designer. |

## 6. Hướng dẫn chạy project

1. Mở `NumberMerge.ioc` bằng STM32CubeMX để xem hoặc điều chỉnh cấu hình phần cứng.
2. Mở `TouchGFX/NumberMerge.touchgfx` trong TouchGFX Designer để chỉnh sửa giao diện. Chọn **Generate Code** sau khi thay đổi.
3. Import project hiện có từ thư mục `STM32CubeIDE`, sau đó Build cấu hình Debug và nạp chương trình xuống board bằng ST-LINK.
4. Có thể chạy **Run Simulator** trong TouchGFX Designer và sử dụng các phím W, A, S, D để di chuyển, U để Undo.

## Lời cảm ơn

Nhóm xin chân thành cảm ơn Thầy Nguyễn Đức Tiến đã hướng dẫn và hỗ trợ nhóm trong quá trình thực hiện project thuộc học phần IT4210. Thông qua quá trình thiết kế, lập trình và kiểm thử trên phần cứng thực tế, nhóm đã có cơ hội củng cố kiến thức hệ thống nhúng và nâng cao kỹ năng làm việc nhóm.

## Tài liệu tham khảo

- [STM32F429I-DISCOVERY – STMicroelectronics](https://www.st.com/en/evaluation-tools/32f429idiscovery.html)
- [Tài liệu TouchGFX](https://support.touchgfx.com/docs/introduction/welcome)
- [Project tham khảo HNF_Game2048](https://github.com/HThiuhiu/HNF_Game2048)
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

### 3.1. Cấu trúc thư mục

Project được tổ chức thành các nhóm mã nguồn điều khiển phần cứng, middleware, thuật toán game và giao diện đồ họa. Các thư mục và file quan trọng có cấu trúc như sau.

```text
NumberMerge/
├── NumberMerge.ioc                  # Cấu hình ngoại vi STM32CubeMX
├── STM32F429XX_FLASH.ld             # Phân bố các vùng nhớ
├── Core/
│   ├── Inc/                        # Header và cấu hình HAL, FreeRTOS
│   ├── Src/
│   │   ├── main.c                  # Khởi tạo ngoại vi và chạy RTOS
│   │   ├── stm32f4xx_hal_msp.c       # Cấu hình GPIO, ADC, DMA cấp thấp
│   │   └── stm32f4xx_it.c            # Các hàm xử lý ngắt
│   └── Startup/                    # Reset_Handler, vector ngắt
├── Drivers/                        # CMSIS, HAL và BSP
├── Middlewares/                    # Thư viện FreeRTOS và TouchGFX
├── TouchGFX/
│   ├── NumberMerge.touchgfx        # Project thiết kế giao diện
│   ├── App/                        # Điểm khởi tạo và task TouchGFX
│   ├── target/                     # HAL đồ họa, driver cảm ứng
│   ├── assets/                     # Hình ảnh, font và nội dung văn bản
│   ├── generated/                  # Mã giao diện do Designer tự sinh
│   └── gui/
│       ├── include/gui/
│       │   ├── input/Joystick.hpp  # Nhận dạng hướng joystick
│       │   ├── game/GameLogic.hpp  # Khai báo thuật toán game
│       │   ├── model/              # Model, ModelListener
│       │   └── *_screen/           # Khai báo View, Presenter
│       └── src/
│           ├── game/GameLogic.cpp  # Cài đặt thuật toán game
│           ├── model/Model.cpp     # Điều phối dữ liệu và trạng thái
│           └── *_screen/           # Cài đặt View, Presenter từng màn hình
├── STM32CubeIDE/                    # Cấu hình build và debug
├── tests/                           # Kiểm thử C++ độc lập
├── docs/images/                     # Ảnh minh họa sản phẩm
└── readme.md
```

### 3.2. Mô hình Model–View–Presenter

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
| ModelListener | Cung cấp các hàm thông báo thay đổi dữ liệu hoặc kết thúc ván cho Presenter |
| Presenter | Trao đổi dữ liệu và sự kiện giữa Model và View |
| View | Hiển thị bàn cờ, điểm số và xử lý tương tác giao diện |

Model có vòng đời xuyên suốt ứng dụng, trong khi View và Presenter được TouchGFX tạo và liên kết khi chuyển màn hình. Cách tổ chức này giúp lưu giữ bàn cờ, điểm số và trạng thái ván chơi khi người dùng mở màn hình xác nhận thoát rồi quay trở lại.

## 4. Các luồng xử lý chính

### 4.1. Thu nhận và xử lý tín hiệu joystick

Hàm `HAL_ADC_Start_DMA()` trong `main.c` khởi động ADC1 và DMA2. ADC1 quét PA0 và PA5 với độ phân giải 12 bit, thời gian lấy mẫu 480 chu kỳ. DMA2 Stream 0, Channel 0 hoạt động ở chế độ Circular, tự động ghi kết quả vào mảng hai phần tử 16 bit.

```text
Joystick → ADC1 → DMA2 → joystick_data[2]
                             ↓
                      Model::tick()
                             ↓
                      Joystick::read()
                             ↓
                      MoveDirection
```

Hàm `Joystick::read()` sử dụng giá trị tâm của PA0 khoảng 2025 và PA5 khoảng 1800, được xác định bằng đo ADC trên board. Vùng chết 350 và ngưỡng kích hoạt 600 giúp nhận dạng hướng gạt ổn định với biên độ thực tế của joystick. Phần mềm so sánh độ lệch tuyệt đối của hai trục và chọn hướng có độ lệch lớn hơn. Biến trạng thái `ready` bảo đảm mỗi lần gạt chỉ tạo một lượt di chuyển, sau đó joystick phải trở về vùng tâm để nhận thao tác tiếp theo.

### 4.2. Thuật toán di chuyển và gộp ô

Bàn cờ được lưu trong mảng hai chiều `int cells[4][4]`, trong đó giá trị 0 biểu diễn ô trống. Hàm `GameLogic::move()` xử lý một lượt di chuyển theo bốn hướng.

1. Xác định thứ tự đọc từng hàng hoặc cột theo hướng gạt bằng hàm `cellAt()`.
2. Dồn các ô khác 0 và gộp hai ô liền kề có cùng giá trị bằng hàm `mergeLine()`. Mỗi ô chỉ được tham gia gộp một lần trong một lượt.
3. So sánh bàn cờ sau khi di chuyển với trạng thái trước đó.
4. Với nước đi hợp lệ, cộng điểm bằng tổng giá trị các ô vừa được gộp và sinh một ô số mới ngẫu nhiên. Ô mới có xác suất khoảng 90% là số 2 và 10% là số 4.
5. Kiểm tra điều kiện kết thúc ván. Game Over xảy ra khi không còn ô trống và không còn cặp ô liền kề cùng giá trị.

Ví dụ dồn hàng `[2, 0, 2, 4]` sang trái thu được `[4, 4, 0, 0]` trước khi sinh ô mới. Điểm được cộng thêm 4.

### 4.3. Luồng điều khiển game và hiển thị

Sau khi Reset, chương trình chạy `main()` để khởi tạo phần cứng, TouchGFX và FreeRTOS. GUI Task bắt đầu xử lý các frame theo tín hiệu đồng bộ VSync của LCD.

Khi người chơi nhấn PLAY, callback của `StartGameViewBase` yêu cầu chuyển sang GameScreen. `GameScreenPresenter::activate()` gọi `Model::enterGame()` và khởi tạo bàn cờ với hai ô số ngẫu nhiên.

Trong quá trình chơi, luồng cập nhật bàn cờ diễn ra như sau.

```text
FrontendApplication::handleTickEvent()
    → Model::tick()
    → Joystick::read()
    → Model::move()
    → GameLogic::move()
    → ModelListener::boardChanged()
    → GameScreenPresenter::boardChanged()
    → GameScreenView::updateBoardUI()
    → LCD
```

View lấy giá trị từ Presenter, chuyển số thành chuỗi Unicode, cập nhật màu và nội dung của 16 ô, sau đó gọi `invalidate()` để TouchGFX vẽ lại các vùng thay đổi. Dữ liệu đồ họa được lưu trong framebuffer trên SDRAM và hiển thị thông qua LTDC.

### 4.4. Undo, điểm số và bảng xếp hạng

Trước mỗi nước đi hợp lệ, GameLogic lưu lại bàn cờ, điểm số và trạng thái sinh số ngẫu nhiên. Khi nhấn Undo, các dữ liệu này được khôi phục và số lượt Undo giảm đi một. Mỗi ván có tối đa 3 lượt Undo và người chơi cần thực hiện một nước đi hợp lệ mới được Undo tiếp.

Model quản lý bốn trạng thái Idle, Playing, Paused và Finished. Khi mở màn hình xác nhận kết thúc, game chuyển sang Paused. Chọn RESUME sẽ tiếp tục trên bàn cờ hiện tại. Khi kết thúc ván, Model đưa điểm cuối ván vào bảng xếp hạng 5 điểm cao nhất, được sắp xếp giảm dần và lưu trong RAM.

Best Score được xác định bằng giá trị lớn nhất giữa điểm của ván hiện tại và điểm đứng đầu bảng xếp hạng, bảo đảm nhất quán cả khi người chơi sử dụng Undo.

## 5. Chức năng và kết quả thực hiện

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

## 6. Phân công công việc

| Thành viên | MSSV | Công việc phụ trách |
| --- | --- | --- |
| Trần Lê Ngọc Tâm | 202416346 | Lắp ráp mạch, cấu hình firmware và các ngoại vi, thiết lập luồng thu nhận và xử lý tín hiệu joystick. |
| Nguyễn Công Vinh | 202400083 | Xây dựng thuật toán và logic trò chơi, xử lý các quy tắc di chuyển, gộp ô và tính điểm. |
| Hoàng Thế Hiếu | 202400043 | Xây dựng các lớp View và Presenter, tích hợp dữ liệu game với giao diện và xử lý sự kiện tương tác. |
| Phạm Văn Sâm | 202400114 | Thiết kế giao diện đồ họa, bố trí widget và thiết lập tương tác giữa các màn hình bằng TouchGFX Designer. |

## 7. Hướng dẫn chạy project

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
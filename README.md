# ⚔️ ArenaRPG

**ArenaRPG** là một tựa game nhập vai (RPG) theo lượt chạy trên nền tảng console, được xây dựng hoàn toàn bằng ngôn ngữ **C++**. Trò chơi áp dụng mô hình Lập trình Hướng đối tượng (OOP) rõ ràng, cho phép người chơi hóa thân thành các anh hùng, sử dụng kỹ năng, quản lý vật phẩm và chiến đấu vượt qua các thử thách trong Đấu trường / Hầm ngục để đối đầu với Boss.

---

## ✨ Tính năng nổi bật (Dự kiến dựa trên cấu trúc mã nguồn)

* **Hệ thống Nhân vật đa dạng:** Phân tách rõ ràng giữa Anh hùng (Heroes) và Trùm (Boss) với các chỉ số và lối chơi riêng biệt.
* **Hệ thống Kỹ năng & Trạng thái:** Hỗ trợ các hiệu ứng trạng thái (Buff/Debuff) và kỹ năng đặc trưng cho từng nhân vật.
* **Quản lý Vật phẩm (Item):** Cho phép thu thập và sử dụng vật phẩm hỗ trợ trong quá trình chiến đấu.
* **Đấu trường / Hầm ngục (Dungeon Arena):** Hệ thống trận đấu theo lượt với nhiều màn chơi/thử thách.
* **Đánh giá trận đấu (Battle Grade):** Hệ thống chấm điểm và xếp hạng hiệu suất của người chơi sau mỗi trận chiến.

---

## 📂 Cấu trúc dự án

Mã nguồn được tổ chức theo cấu trúc module hóa (tách biệt file header `.h` và file thực thi `.cpp`):

```text
ArenaRPG/
├── main.cpp               # Điểm bắt đầu của chương trình (vòng lặp chính, menu)
├── Game.h / Game.cpp      # Quản lý luồng trò chơi và trạng thái game tổng thể
├── Character.h / .cpp     # Lớp cơ sở cho mọi nhân vật (chỉ số HP, ATK, DEF...)
├── HeroesAndBoss.h / .cpp # Định nghĩa các lớp Anh hùng và Boss kế thừa từ Character
├── StatusAndSkill.h / .cpp# Quản lý kỹ năng chiến đấu và các hiệu ứng trạng thái
├── Item.h / Item.cpp      # Hệ thống vật phẩm và cơ chế sử dụng
├── DungeonArena.h / .cpp  # Logic xử lý trận đấu trong Đấu trường / Hầm ngục
├── BattleGrade.h          # Hệ thống tính toán và xếp hạng kết quả trận đấu
├── GameSupport.h / .cpp   # Các hàm tiện ích hỗ trợ (nhập xuất, xử lý console...)
└── HUONG_DAN.txt          # Tài liệu hướng dẫn cơ bản đi kèm
```

---

## 🛠️ Yêu cầu hệ thống & Biên dịch

### Yêu cầu
* Trình biên dịch C++ hỗ trợ chuẩn **C++11** trở lên (như `g++`, `clang++`, hoặc MSVC trên Visual Studio).
* Môi trường: Windows / Linux / macOS (Terminal/Command Prompt).

### Cách biên dịch và chạy game

#### Sử dụng g++ (MinGW / Linux / macOS)
Mở terminal tại thư mục `ArenaRPG/` và chạy lệnh sau:

```bash
g++ -std=c++11 *.cpp -o ArenaRPG
```

Sau khi biên dịch thành công, chạy game bằng lệnh:
* **Trên Windows:**
  ```cmd
  ArenaRPG.exe
  ```
* **Trên Linux / macOS:**
  ```bash
  ./ArenaRPG
  ```

#### Sử dụng IDE (Dev-C++, Code::Blocks, Visual Studio)
1. Mở IDE và tạo một dự án C++ Console mới.
2. Thêm toàn bộ các file `.h` và `.cpp` trong thư mục `ArenaRPG/` vào dự án.
3. Nhấn **Build & Run** (thường là `F9`, `F11` hoặc `Ctrl + F5` tùy IDE).

---

## 🎮 Hướng dẫn chơi cơ bản

Bạn có thể tham khảo thêm chi tiết trong file `HUONG_DAN.txt` nằm trong thư mục dự án. Nhìn chung:
1. Khởi chạy game và chọn chế độ/nhân vật từ menu chính.
2. Trong trận đấu, sử dụng bàn phím để lựa chọn hành động (Tấn công, Dùng kỹ năng, Dùng vật phẩm...).
3. Theo dõi các hiệu ứng trạng thái và lượng máu để tối ưu chiến thuật và đạt **Battle Grade** cao nhất.

---

## 🤝 Đóng góp & Phát triển

Nếu bạn muốn mở rộng trò chơi, bạn có thể cân nhắc thêm:
* Lưu/tải dữ liệu game (Save/Load system).
* Thêm nhiều loại Boss và trang bị mới trong `HeroesAndBoss` và `Item`.
* Cải thiện giao diện console (thêm màu sắc ANSI, ASCII art).

---
*Được tạo tự động dựa trên cấu trúc mã nguồn `ArenaRPG.zip`.*
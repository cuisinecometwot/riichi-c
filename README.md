# Riichi Mahjong Game

Một game Riichi Mahjong 4 người chơi được viết bằng ngôn ngữ C, sử dụng thư viện GTK+ cho giao diện đồ họa.

## Tính năng

- **Chế độ chơi**: Tonpuusen (East round only)
- **Số người chơi**: 1 người thật + 3 AI
- **Giao diện**: Đồ họa với GTK+ và màu sắc cho các quân bài đặc biệt
- **Tương tác**: Click trực tiếp vào quân bài để loại bài
- **Quân bài có màu**:
  - Manzu (Vạn): Màu đỏ
  - Pinzu (Sách): Màu xanh lá
  - Souzu (Văn): Màu xanh dương
  - Haku (Bạch): Màu trắng
  - Hatsu (Phát): Màu xanh lá
  - Chun (Trung): Màu đỏ
  - Honor tiles khác: Màu vàng

## Cài đặt

### Yêu cầu hệ thống
- Linux/Unix
- GCC compiler
- GTK+ 3.0 library
- pkg-config

### Cài đặt dependencies
```bash
make install-deps
```

### Biên dịch
```bash
make
```

### Chạy game
```bash
./riichi_mahjong
```

Hoặc sử dụng script test:
```bash
./test_game.sh
```

## Điều khiển

- **Click 'Draw Tile' button**: Rút một quân bài từ wall
- **Click trực tiếp vào quân bài**: Loại quân bài đó ra khỏi tay
- **Click Riichi button**: Khai báo Riichi
- **Click action buttons**: Chi, Pon, Kan, Ron, Pass (khi có thể)
- **Click Quit button**: Thoát game

## Luật chơi

### Mục tiêu
Tạo thành một hand hợp lệ gồm 4 bộ 3 quân bài + 1 cặp.

### Các loại bộ bài
- **Triplet (Kou)**: 3 quân bài giống nhau
- **Run (Shun)**: 3 quân bài liên tiếp cùng loại
- **Pair (Toitsu)**: 2 quân bài giống nhau

### Các hành động
- **Chi**: Ăn bài để tạo thành run (chỉ từ người bên trái)
- **Pon**: Ăn bài để tạo thành triplet
- **Kan**: Ăn bài để tạo thành bộ 4
- **Ron**: Ăn bài để hoàn thành hand
- **Tsumo**: Tự rút bài để hoàn thành hand

### Yaku (Hand patterns)
- **Riichi**: Khai báo sẵn sàng
- **Tsumo**: Tự rút bài
- **Pinfu**: Hand không có fu
- **Tanyao**: Chỉ có quân bài số 2-8
- **Yakuhai**: Có 3 quân dragon hoặc wind

## Cấu trúc dự án

```
riichi-mahjong/
├── Makefile          # File build
├── README.md         # Hướng dẫn
├── test_game.sh      # Script test game
└── src/
    ├── main.c        # Entry point và game loop
    ├── game.c        # Logic game chính
    ├── game.h
    ├── tiles.c       # Xử lý quân bài
    ├── tiles.h
    ├── player.c      # Quản lý người chơi
    ├── player.h
    ├── ai.c          # AI logic
    ├── ai.h
    ├── ui.c          # Giao diện người dùng (GTK+)
    ├── ui.h
    └── rules.c       # Luật chơi và tính điểm
    └── rules.h
```

## Tính năng đã hoàn thành

- ✅ Giao diện đồ họa với GTK+
- ✅ Hệ thống quân bài hoàn chỉnh
- ✅ AI cơ bản
- ✅ Game loop chính với timer
- ✅ Hệ thống điểm cơ bản
- ✅ Các hành động Chi, Pon, Kan, Ron
- ✅ Buttons tương tác
- ✅ Vẽ quân bài với màu sắc
- ✅ Click trực tiếp vào quân bài để loại
- ✅ Mouse click handling
- ✅ Ký tự ASCII cho honor tiles (không lỗi font)
- ✅ Timer cho AI turns
- ✅ Draw Tile button để rút bài thủ công
- ✅ Game flow hoàn chỉnh (player turn → AI turn)

## Tính năng cần phát triển

- 🔄 Logic kiểm tra hand hợp lệ hoàn chỉnh
- 🔄 Tính điểm chi tiết hơn
- 🔄 AI thông minh hơn
- 🔄 Hệ thống dora
- 🔄 Lưu/tải game
- 🔄 Âm thanh
- 🔄 Hoàn thiện callback functions cho actions
- 🔄 Tối ưu hóa giao diện
- 🔄 Thêm animations

## Ghi chú

Game này là một implementation đơn giản của Riichi Mahjong với giao diện đồ họa GTK+. Một số tính năng phức tạp như kiểm tra hand hợp lệ hoàn chỉnh và tính điểm chi tiết vẫn đang được phát triển.

## Thay đổi từ phiên bản CLI

- Chuyển từ NCurses sang GTK+ 3.0
- Thay thế giao diện terminal bằng cửa sổ đồ họa
- Thêm buttons tương tác thay vì keyboard input
- Sử dụng Cairo để vẽ quân bài
- Thêm mouse click handling cho quân bài
- Cải thiện trải nghiệm người dùng
- Sửa lỗi font cho ký tự tiếng Nhật

## License

MIT License 
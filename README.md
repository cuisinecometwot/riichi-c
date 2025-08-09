# Riichi Mahjong Game

Một game Riichi Mahjong 4 người chơi được viết bằng ngôn ngữ C, sử dụng thư viện NCurses cho giao diện terminal.

## Tính năng

- **Chế độ chơi**: Tonpuusen (East round only)
- **Số người chơi**: 1 người thật + 3 AI
- **Giao diện**: Monochrome với màu sắc cho các quân bài đặc biệt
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
- NCurses library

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

## Điều khiển

- **1-9**: Chọn quân bài để loại (theo thứ tự trong tay)
- **R**: Khai báo Riichi
- **P**: Bỏ qua hành động
- **Q**: Thoát game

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
    ├── ui.c          # Giao diện người dùng
    ├── ui.h
    └── rules.c       # Luật chơi và tính điểm
    └── rules.h
```

## Tính năng đã hoàn thành

- ✅ Giao diện terminal với màu sắc
- ✅ Hệ thống quân bài hoàn chỉnh
- ✅ AI cơ bản
- ✅ Game loop chính
- ✅ Hệ thống điểm cơ bản
- ✅ Các hành động Chi, Pon, Kan, Ron

## Tính năng cần phát triển

- 🔄 Logic kiểm tra hand hợp lệ hoàn chỉnh
- 🔄 Tính điểm chi tiết hơn
- 🔄 AI thông minh hơn
- 🔄 Hệ thống dora
- 🔄 Lưu/tải game
- 🔄 Âm thanh

## Ghi chú

Game này là một implementation đơn giản của Riichi Mahjong. Một số tính năng phức tạp như kiểm tra hand hợp lệ hoàn chỉnh và tính điểm chi tiết vẫn đang được phát triển.

## License

MIT License 
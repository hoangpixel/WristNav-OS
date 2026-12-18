# WristNav OS

**v0.0.1-research — F0 (18/12/2026)**

Dự án nghiên cứu độc lập, mục tiêu dài hạn là hiển thị chỉ dẫn từ iPhone trên đồng hồ Redmi Watch 5 Active bằng phần mềm tự phát triển. Không phải firmware có thể cài đặt. Không liên kết với Xiaomi.

- Dự án iPhone hiện hành: https://github.com/hoangpixel/WristNav (giữ nguyên).
- Thiết bị đích: M2351W1, firmware 2.2.111; mã vùng n65agl Global dự kiến, chưa xác nhận trên thiết bị.
- Windows + VS Code là môi trường phát triển chính.
- Không yêu cầu chức năng sức khỏe. Màn hình, Bluetooth, cảm ứng, rung, pin và sạc vẫn là yêu cầu phần cứng.

## Quyết định hiện tại

GO cho nghiên cứu tài liệu và mô phỏng offline; NO-GO cho thử nạp firmware, thay đổi bootloader, tháo đồng hồ hoặc giao tiếp thử nghiệm ghi dữ liệu trên thiết bị thật. Chưa có bằng chứng custom image boot và đường phục hồi đã kiểm chứng trên đúng mẫu.

## Tài liệu

- [Tính khả thi](docs/FEASIBILITY.md)
- [Phần cứng](docs/HARDWARE.md)
- [Phân tích firmware](docs/FIRMWARE_ANALYSIS.md)
- [Phục hồi](docs/RECOVERY_PLAN.md)
- [Lộ trình](docs/ROADMAP.md)
- [Bằng chứng và nguồn](research/EVIDENCE.md)

Các thư mục firmware, simulator, protocol, tools và tests hiện chỉ là chỗ dành cho các phase sau.

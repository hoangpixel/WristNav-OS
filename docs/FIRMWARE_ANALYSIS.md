# Phân tích firmware — F0

Đối chiếu ngày 18/12/2026 bằng tài liệu công khai và đọc tĩnh mã nguồn trên GitHub. Firmware, gói OTA và công cụ nạp nằm ngoài phạm vi kiểm thử F0.

## ProbeWatch và Byterialab

- ProbeWatch ghi nhận kênh OTA qua Bluetooth Classic SPP trên M2351W1 chạy 2.2.111 ngày 27/11/2026. Phân tích tĩnh gói cập nhật mô tả kiểm tra RSA-2048 và chuỗi chứng thư. Báo cáo truyền gói từ client nghiên cứu ghi nhận phiên truyền dừng giữa chừng. Khả năng mở kênh hoặc chuyển một phần gói chỉ chứng minh lớp truyền tải. [Các đường nạp của ProbeWatch](https://cperales.github.io/probewatch/firmware-flashing/) · [Phân tích 2.2.111](https://cperales.github.io/probewatch/firmware/#update-verification) · [Theo dõi phép đo SPP](https://github.com/cperales/probewatch/issues/18).
- ProbeWatch để ngỏ custom boot qua các đường phần cứng. Byterialab xác nhận đọc chip flash trên Watch 5 Active và tìm thấy bản sao ứng dụng nén. Bài viết ghi nhận màn hình hỏng một nửa sau nghiên cứu và không báo cáo phục hồi firmware đầy đủ hay boot custom image. Nhận định về kiểm tra khi khởi động còn thiếu phép thử khởi động custom trên 2.2.111. [Byterialab, phần flash](https://blog.byterialab.com/reversing-the-xiaomi-redmi-watch-through-crafted-watchfaces/#0x03-external-flash-analysis) · [Kết quả cuối bài](https://blog.byterialab.com/reversing-the-xiaomi-redmi-watch-through-crafted-watchfaces/#0x0a-closing-thoughts).

## WatchU OS của Tri Wahyu

Kho nhắm tới M2351W1 / `lchz.watch.n65agl`, tham chiếu firmware 2.2.110. Đặc tả mô tả RT-Thread, LVGL và ứng dụng Mi WatchU cho Android. Lịch sử commit có mã C cho OS và một tệp được đặt tên `watchu_os_v1.0.0.bin`. [Đặc tả tại commit đã đọc](https://github.com/triwahyu45/RE_Redmi-Watch-5-Active/blob/7eee280719fe747a6c7dcea90dab90f4007d2a34/docs/CUSTOM_OS_SPEC.md) · [Commit thêm mã và gói](https://github.com/triwahyu45/RE_Redmi-Watch-5-Active/commit/bd3009d6bf6bbcfdd9c221ceb15809bc8c0bf2e6).

- Script đóng gói mặc định lấy hai section có sẵn từ thư mục giải nén và ghi gói mang tên WatchU OS. Đường mặc định không biên dịch mã C, cũng không thể hiện việc đưa executable mới từ mã C đó vào gói. F0 chỉ đọc script và metadata tệp, chưa định danh nội dung binary đã commit. [Script tại commit đã đọc](https://github.com/triwahyu45/RE_Redmi-Watch-5-Active/blob/7eee280719fe747a6c7dcea90dab90f4007d2a34/scripts/pack_custom_firmware.py#L61-L72).
- Nút flash trong Mi WatchU gọi bộ biên dịch watchface rồi gửi watchface. Sau khi hàm gửi trả về, UI báo WatchU OS đang hoạt động. Đoạn mã này không chờ thiết bị khởi động lại hoặc báo định danh của custom image. Đây là hành vi suy ra từ mã ở commit 7eee280, chưa chạy ứng dụng. [Màn hình flash tại commit đã đọc](https://github.com/triwahyu45/RE_Redmi-Watch-5-Active/blob/7eee280719fe747a6c7dcea90dab90f4007d2a34/MiWatchU/app/src/main/java/com/triwahyu/miwatchu/ui/screens/FlashOSScreen.kt#L109-L140).
- Tại thời điểm đối chiếu, GitHub Releases trống. Qua README, đặc tả, lịch sử commit, Releases, Issues công khai và tìm kiếm theo tên dự án, F0 chưa tìm thấy video khởi động xác định được model và firmware, log boot gắn với custom image, xác nhận độc lập hoặc lần phục hồi stock. Kết luận giới hạn trong nguồn công khai đã kiểm tra. [Releases](https://github.com/triwahyu45/RE_Redmi-Watch-5-Active/releases) · [Issues](https://github.com/triwahyu45/RE_Redmi-Watch-5-Active/issues).

## OpenSiFli

SDK công khai liệt kê hỗ trợ họ SF32LB55 từ v2.3.0. Danh sách board v2.3 và hiện hành nêu 551-HDK (`eh-lb551`) với cấu hình HCPU và LCPU. F0 chưa xác minh BSP đúng board M2351W1, driver ngoại vi hay đường nạp được Xiaomi hỗ trợ cho bản retail. [SDK chính thức](https://github.com/OpenSiFli/SiFli-SDK) · [Danh sách board v2.3](https://docs.sifli.com/projects/sdk/v2.3/sf32lb55x/supported_boards/index.html) · [Danh sách board hiện hành](https://docs.sifli.com/projects/sdk/latest/en/sf32lb52x/supported_boards/index.html).

**Quyết định F0:** NO-GO cho OTA tùy chỉnh, ghi flash qua phần cứng và thử boot custom trên M2351W1 2.2.111. Tiếp tục đối chiếu tài liệu trong F1 sau khi được duyệt.

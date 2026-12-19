# CI2 — Kiểm thử tự động WristNav OS

[WristNav CI](../.github/workflows/ci.yml) kiểm tra mã nguồn trên máy tính. [CI1 đạt trên main](https://github.com/hoangpixel/WristNav-OS/actions/runs/50501497317) tại 3499f46. Lượt chạy đó là thử nghiệm thủ công. Trạng thái hiện tại có trên [trang Actions](https://github.com/hoangpixel/WristNav-OS/actions/workflows/ci.yml).

| Sự kiện | Khi nào kiểm thử |
|---|---|
| `push` | Chỉ nhánh main, bao gồm commit merge. Push lên nhánh tính năng hoặc tag không kích hoạt sự kiện này trong CI. |
| `pull_request` | Đích main, kể cả Draft. Chạy khi mở, mở lại, cập nhật commit hoặc đổi nhánh đích sang main. Chỉnh riêng tiêu đề hoặc mô tả có thể tạo lượt edited với job SKIP. |
| `workflow_dispatch` | Giữ lựa chọn thủ công trong Actions → WristNav CI → Run workflow. Không dùng thay bằng chứng chạy tự động. |

[GitHub kiểm tra PR trên bản hợp nhất tạm](https://docs.github.com/en/actions/reference/workflows-and-actions/events-that-trigger-workflows#pull_request). Khi PR xung đột, cần giải quyết xung đột trước. Kiểm tra sự kiện, nhánh đích, SHA và log job host của phiên bản mới nhất. Không coi job bị bỏ qua hoặc hủy là kết quả đạt. Workflow không tự merge hoặc thiết lập bảo vệ nhánh.

## Phạm vi và chi phí

Một job chạy trên runner GitHub tiêu chuẩn `ubuntu-24.04`, tối đa 10 phút. Theo [chính sách tính phí GitHub Actions](https://docs.github.com/en/billing/concepts/product-billing/github-actions), runner tiêu chuẩn miễn phí cho kho công khai. **Dự kiến 0 đồng** khi giữ các điều kiện này. Job kiểm tra kho công khai, không dùng larger runner, không lưu artifact hoặc cache gói. Xác minh lại trạng thái kho và biểu phí khi thay đổi cấu hình.

- Quyền token chỉ đọc nội dung, không lưu thông tin xác thực Git. Không yêu cầu secret của dự án. Ở cấp job, một nhóm concurrency cho mỗi ref, lượt mới hủy lượt cũ cùng ref.
- Khóa [checkout v7.0.1](https://github.com/actions/checkout/releases/tag/v7.0.1) và [setup-node v7.2.0](https://github.com/actions/setup-node/releases/tag/v7.2.0) bằng SHA đầy đủ. Node.js 24.20.0 cố định. Không cài thư viện npm hoặc pip. GitHub có thể tải action và Node trong bước chuẩn bị.
- GCC, CMake, Ninja, Python và Chrome theo [ảnh Ubuntu 24.04](https://github.com/actions/runner-images/blob/main/images/ubuntu/Ubuntu2404-Readme.md) do GitHub cập nhật. Khi tái hiện lỗi cần ghi lại phiên bản ảnh runner. Đây không phải môi trường build tái lập từng byte.
- Không chạy Gen2, build SDK, native LVGL, firmware, IPA hoặc APK. Không kết nối thiết bị, tải mẫu cộng đồng, dùng khóa hay sửa dự án iOS.

## Các bước và tiêu chí đạt

| Kiểm tra | Điều kiện |
|---|---|
| [Markdown](../tools/check_docs.py) | Đọc các tệp Markdown theo dõi bằng Git. Kiểm tra tiêu đề, khối mã đóng, dấu xung đột, số cột bảng và đích liên kết nội bộ dạng inline, gồm fragment tiêu đề Markdown. Giới hạn ở cú pháp dùng trong kho, không kiểm tra URL ngoài, HTML hoặc toàn bộ GFM. |
| CMake và CTest | Build Release C++17 bằng Ninja, tắt native. Danh sách JSON phải có cả navigation_cpp và navigation_js_reference. Chạy toàn bộ CTest của cấu hình này với giới hạn 60 giây mỗi bài. |
| [Web](../tools/check_browser.py) | Node kiểm tra cú pháp. Chrome headless mở trang kiểm thử từ tệp, dùng profile tạm, yêu cầu ít nhất 14 mục, trạng thái đạt và tổng số khớp. Không đánh giá hình ảnh bằng mắt. |
| Watchface khi có W0.1 | Nếu thiếu cả thư mục watchface, in SKIP. Nếu đã có thư mục, bắt buộc có demo.html, face.js và verify.py. Đối chiếu dữ liệu RGB565 với pixel gốc và pixel hiển thị bằng verifier của dự án trong bộ nhớ. Không xuất gói hoặc kiểm tra widget firmware. |

## Tái lập cục bộ

Dùng checkout Git của dự án. Từ thư mục gốc với Python 3.10+, Node.js, Chrome, Ninja và CMake 3.20+ cho các tùy chọn CTest bên dưới, chạy trên Ubuntu như sau.

```sh
python3 -I tools/check_docs.py
cmake -S . -B build/ci0 -G Ninja -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON -DWRISTNAV_BUILD_NATIVE_SIM=OFF
cmake --build build/ci0 --parallel 2
ctest --test-dir build/ci0 -N
ctest --test-dir build/ci0 --output-on-failure --no-tests=error --timeout 60
for file in simulator/*.js tests/simulator.js; do node --check "$file" || exit 1; done
python3 -I -B tools/check_browser.py
```

Trên Windows dùng [MSYS2 UCRT64](../README.md#kiểm-thử-cục-bộ) và Python. Có thể đặt biến môi trường tạm trong phiên PowerShell để chọn Edge.

```powershell
$env:BROWSER_BIN = "C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe"
python -I tools/check_docs.py
python -I -B tools/check_browser.py
```

## CI3 — Hợp nhất nghiên cứu sau khi nghiệm thu CI2

Bảng ghi lại commit và đích ban đầu ngày 19/12/2026. Khi triển khai CI3, chỉ đổi đích hoặc mở lại chưa đủ để xác nhận CI chạy trên các nhánh cũ. Mỗi nhánh nhận main bằng merge commit để kiểm tra bản cập nhật trước khi hợp nhất. Các SHA ban đầu vẫn nằm trong lịch sử.

| Thứ tự | Head dự kiến | Đích ban đầu | Điểm kiểm tra |
|---|---|---|---|
| #12 M2.2 | 51457a8 | main | PR đã mở trước CI2. Nếu thiếu lượt tự động, mở lại PR theo phê duyệt hoặc cập nhật nhánh bằng merge main để chạy trên cây mới. |
| #13 M2.3 | ea180cc | nhánh #12 | Bảo toàn báo cáo M2.2 và đối chiếu đăng ký runtime. |
| #14 P0 | 6fccc43 | nhánh #13 | Kiểm tra phần bổ sung trong AGENTS.md trước và sau merge. |
| #15 W0 | e729730 | nhánh #14 | Rà soát trạng thái NO-GO thiết bị và liên kết tài liệu. |
| #16 W0.1 | 292694f | nhánh #15 | Bắt đầu yêu cầu PASS W0.1 RGB565, 246.872 byte. |
| #17 W0.2 | 6c43736 | nhánh #16 | Kiểm tra thêm bản xem trước widget bằng Edge ngoài CI. |
| #18 W0.3 | aa5ec3e | nhánh #17 | Giữ bộ kiểm tra mẫu offline tách khỏi CI. |
| #19 W0.4 | cad0606 | nhánh #18 | Giữ Gen2 đóng băng. Cập nhật trạng thái nghiên cứu trong README khi nghiệm thu. |

1. Xử lý tuần tự, giữ lịch sử bằng merge commit. Chỉ chuyển đích PR kế tiếp sang main sau khi commit cha đã có trên main. Giữ các nhánh nguồn. Kiểm tra lại diff ba chấm từ merge base để loại trừ thay đổi lặp hoặc ngoài phạm vi.
2. Nếu xung đột, hợp nhất main vào nhánh PR đang xử lý, giải quyết từng phần của ROADMAP, EVIDENCE và tài liệu liên quan, giữ cả CI2 và kết quả nghiên cứu. Không force push. Nếu có thay đổi bất ngờ về quy tắc hoặc workflow, dừng để duyệt. Chạy lại kiểm tra cục bộ trước khi đẩy bản sửa.
3. So sánh blob bằng `git rev-parse HEAD:AGENTS.md` trên cây dự kiến và sau từng merge. Trước #14 giữ `e83bb1e7d0dd3ced071e4756c061e7dc2b2c63b4`. Từ #14 giữ `5b30983e1f4be11df5e2711dcfd2b319a02e76d5`. Nếu main có quy tắc mới, rà diff thủ công để giữ cả hai bộ yêu cầu. Bảo toàn HyperOS, Mi Fitness và giới hạn chỉ dùng phần mềm trong suốt chuỗi.
4. Chờ PR CI đạt và kiểm tra đúng SHA trước khi đưa từng PR ra khỏi Draft và merge theo phê duyệt. Chờ push CI đạt trên đúng commit main rồi mới tiếp tục. Watchface SKIP được dự kiến qua #15, từ #16 phải kiểm tra log PASS. Không suy ra khả năng chạy trên đồng hồ từ CI.

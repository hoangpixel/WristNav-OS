# CI0 — Kiểm thử WristNav OS trên máy tính

**Chỉ chạy thủ công, chưa chạy trên GitHub.** Ngày 19/12/2026, kho hoangpixel/WristNav-OS là Public, nhánh mặc định là main. [Workflow](../.github/workflows/ci.yml) chỉ khai báo `workflow_dispatch`. Tạo nhánh, push và mở PR không kích hoạt CI0.

## Phạm vi và chi phí

Một job chạy trên runner GitHub tiêu chuẩn `ubuntu-24.04`, tối đa 10 phút. Theo [chính sách tính phí GitHub Actions](https://docs.github.com/en/billing/concepts/product-billing/github-actions), runner tiêu chuẩn miễn phí cho kho công khai. **Dự kiến 0 đồng** khi giữ các điều kiện này. Job kiểm tra kho công khai, không dùng larger runner, không lưu artifact hoặc cache gói. Xác minh lại trạng thái kho và biểu phí trước khi duyệt chạy.

- Quyền token chỉ đọc nội dung, không lưu thông tin xác thực Git. Không yêu cầu secret của dự án. Một nhóm concurrency cho mỗi ref, lượt mới hủy lượt cũ cùng ref.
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

## Nhánh, kết quả và phê duyệt

CI0 xuất phát từ main tại 89494cb. Tại lúc khảo sát, các Draft PR nghiên cứu tạo thành chuỗi từ [#12](https://github.com/hoangpixel/WristNav-OS/pull/12) đến [#19](https://github.com/hoangpixel/WristNav-OS/pull/19). #12 hướng vào main, mỗi PR tiếp theo hướng vào nhánh của PR ngay trước. W0.4 dừng ở cad0606. CI0 độc lập với chuỗi này, không nhập các tệp nghiên cứu.

Kiểm tra cục bộ Windows x64 đạt CTest 2/2 và Edge 14/14. Nhánh CI0 chưa có watchface. Kiểm tra riêng ba tệp W0.1 từ cad0606 trong thư mục tạm đạt 246.872 byte ở 320 × 385. Các kết quả này chưa xác minh Ubuntu, GitHub Actions, khả năng cài đặt hoặc chạy trên M2351W1.

1. Duyệt cấu hình CI0 và quyết định riêng việc đưa workflow lên main. [GitHub yêu cầu workflow có trên nhánh mặc định](https://docs.github.com/en/actions/how-tos/manage-workflow-runs/manually-run-a-workflow) trước khi nhận yêu cầu thủ công. Không cần merge PR nghiên cứu.
2. Chờ phê duyệt lượt chạy đầu. Khi đã được duyệt và xác nhận chi phí, người có quyền ghi chọn **Actions → WristNav CI → Run workflow → main**. [Badge](https://docs.github.com/en/actions/how-tos/monitor-workflows/add-a-status-badge) trong README trỏ tới trạng thái thật của main, có thể chưa hiển thị trước đó.
3. Xem log từng bước và phân biệt SKIP với PASS. Chỉ sau nghiệm thu mới xem xét bổ sung push và pull_request trong thay đổi riêng. Không đặt CI0 thành kiểm tra bắt buộc khi còn chạy thủ công.

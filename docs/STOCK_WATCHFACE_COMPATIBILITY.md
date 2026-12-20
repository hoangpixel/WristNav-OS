# W0.13 — Stock Watchface Compatibility & Safe Activation

20/12/2026 · Redmi Watch 5 Active M2351W1 · Global n65agl V2.2.111 · profile mục tiêu 3651 · 320 × 385 · 0 đồng

**NO-GO cho truyền thử và W1.0.** Firmware có đường từ xử lý tải thành công tới thay ID. Chưa xác minh một chế độ cài cách ly cho mặt thường, khả năng gỡ mà giữ nguyên mặt hiện tại hoặc rollback bảo toàn Mi Fitness. Chưa có gói Xiaomi đủ xuất xứ để đối chứng độc lập. W0.13 chỉ đánh giá phòng ngừa trước kích hoạt. [Rủi ro recovery W0.12](BOOTLOOP_RECOVERY_DEEP_INVESTIGATION.md) vẫn áp dụng.

## Nguồn và phạm vi

Ngày kiểm tra cho toàn bộ bảng là 20/12/2026. Chỉ dùng tài liệu công khai, mã nguồn upstream và đầu vào đã có trong build cục bộ. Không lấy dữ liệu tài khoản hoặc truy cập thiết bị. Không tạo BIN, không phân phối mẫu.

| Nguồn | Byte | SHA-256 | Mức chứng cứ |
|---|---:|---|---|
| [Xiaomi Global](https://www.mi.com/global/product/redmi-watch-5-active/) và [FAQ về số mặt](https://www.mi.com/global/support/faq/details/KA-484712/) | — | — | Mặt cài sẵn và mặt tải qua Mi Fitness là hai tập riêng. Không có tệp gốc kèm phiên bản đích trong nguồn đã kiểm tra. |
| [Light burst theo ProbeWatch](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/watchface-installers.md) | 423316 theo tác giả | Chưa có | OBSERVED upstream 29/11/2026 trên 2.2.111. Chưa có chuỗi nguồn từ Xiaomi tới tệp, xác nhận Global/profile hoặc bằng chứng iPhone. |
| [OTA đã khóa ở M2.1](QJS_RUNTIME_RESEARCH.md) | 3452039 | `c3aa723aed0987faec8d568aa25226c35ff2c8e0370b6c9c367b824307e6358e` | Firmware stock dùng đối chiếu nguồn. |
| [image1 từ W0.10](WATCHFACE_RECOVERY_INVESTIGATION.md) | 5578752 | `3b903d064de7e82b9237900d6e6760a52fb606748226b4914a787b201fd803b2` | Mã stock dùng truy vết tĩnh. |
| [Tech HUD VI v1.1.5](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi/releases/tag/v1.1.5) | 80460 | `6499c8028245a4c6f0a5b2f352fabb14f639667a4587af0c587d67e94bfe135b` | Cộng đồng, có nguồn. |
| [Two Skies Pop](https://github.com/xag/watch-faces/tree/169d3913a4e23b060913a3fcfc89d5f81c1db561/redmi-watch-5-active/two-skies) | 449052 | `6a461ee1df39a0c23fa290a3b6678caf367d4a0a5eb3122d3dd1fe2b2a7c18f1` | Cộng đồng, thiếu cặp nguồn. |
| [NothingRus V2](https://github.com/drhack999/redmi-watch-5-active-ai/tree/c77b4582fd1cee59d9542996f49c92d930e40f49/watchface) | 101004 | `23d334eca378f97348413e93ff74424287b77e6c878b14c957326a150b0dbc9b` | Cộng đồng, có nguồn. |

Rà soát danh mục công khai theo tên thiết bị, n65agl, 3651 và Light burst. Cây [ProbeWatch e0f9ef2](https://github.com/cperales/probewatch/tree/e0f9ef229ca84c3db47eab9c61b09f046383c563) chỉ có hai BIN mang tên Fallout. Không dùng ảnh quảng cáo, gói cộng đồng hoặc bản dựng lại làm chuẩn Xiaomi. Kiểm tra byte trực tiếp trong OTA có 0 lần gặp magic, image1 có 4 tại 132848, 192f74, 2a944c, 2a9c30. Cả bốn không có bố cục header của ba mẫu sau magic. Phép tìm này không loại trừ dữ liệu đóng gói khác hoặc tài nguyên ở phân vùng khác. **0 mẫu stock đủ điều kiện, 0 lượt validator/decoder trên stock.** Cần URL phân phối hợp lệ hoặc bản tham chiếu được phép nghiên cứu, hash, kích thước và chứng cứ gắn với model, vùng, firmware. Phải rà lại phạm vi kiểm tra trước khi mở rộng danh sách hash.

## Ma trận tương thích Gen2

Đã chạy lại validator kèm ZIP Tech, FPRJ NothingRus và lệnh `python -I -B watchface/gen2_builder.py --compare`. Số liệu chỉ áp dụng cho các hash trên. Đường dẫn đầu vào và điều kiện sử dụng theo [W0.3](DYNAMIC_WATCHFACE_PACKAGE.md), [W0.4](GEN2_COMPILER_VALIDATION.md) và [W0.7](GEN2_PACKAGE_VALIDATOR.md).

| Mẫu | Mục / vị trí có nội dung / binding | Preview offset và kích thước | Khung PASS / WARNING | Kết luận |
|---|---|---|---|---|
| Light burst | Chưa đo | Chưa đo | — | Chỉ có báo cáo cài upstream |
| Tech HUD VI | 31 / 13 / 12 | 67792 · 320 × 385 | 48 / 5 | WARNING |
| Two Skies Pop | 178 / 63 / 59 | 438364 · 180 × 216 | 1139 / 15 | WARNING |
| NothingRus V2 | 37 / 13 / 11 | 89700 · 180 × 216 | 188 / 8 | WARNING |
| WristNav V0.0.3 | Mô hình W0.8 | Tài nguyên rời | 29 / 0 kiểm tra khung riêng | Chưa có container, cấm xuất |

- 246 mục có bảng và descriptor đạt kiểm tra. Ba gói có 89 vị trí hoạt động và 82 binding. Two Skies còn một mục vị trí toàn 0 và năm khoảng cách ký tự chưa giải thích. Nhóm 0 liên kết tọa độ và đích, nhóm 2 ảnh đơn, nhóm 3 danh sách có chiều dài từng khung, nhóm 7 liên kết nguồn và tài nguyên. Chỉ có hai cặp XML. Không nâng giới hạn công cụ thành ngân sách RAM thiết bị.
- Tổng 1403 khung gồm 1354 một dải và 49 hai dải. [Decoder](GEN2_ASSET_DECODER.md) và [encoder/auditor](GEN2_IMAGE_ENCODER.md) kiểm tra bảng BGRA, alpha, chỉ số màu, cây Huffman, DEFLATE, EOB và padding trong phạm vi hỗ trợ. 27 ngoại lệ EOB vẫn chưa giải thích. Preview Two Skies có thứ tự kênh chưa xác minh. Không áp dụng dung sai này cho WristNav. Chưa có đối chứng stock về giới hạn dải, bộ nhớ hoặc thời gian vẽ.
- ProbeWatch mô tả bảng tại 0x1c0, độ dài tệp tại +16, số mục tại +24. Ba BIN cộng đồng đều có +16 = 2048, +24 = 0, +28 = 1, bảng mục từ 256. Không trộn hai sơ đồ. Chưa đủ bản gốc để xác định khác biệt do biến thể hay cách diễn giải.

### Đối chiếu mới giữa firmware và mô hình

Địa chỉ mã là offset hex trong image1, cộng 0x12026000 cho XIP. Offset cấu trúc dưới đây dùng thập phân. VERIFIED tĩnh chỉ mô tả đường mã đã đọc. OBSERVED chỉ áp dụng cho mẫu cụ thể.

1. 2a939c đọc 168 byte vào đối tượng +12. 2a93b8 lấy word +44 của đối tượng, tương ứng +32 trong tệp. 14ca00 đọc 24 byte tại đích và đặt con trỏ RAM đến đích +20. Phù hợp biên preview của cả ba mẫu. Descriptor 12 byte của toolkit và con trỏ sâu hơn 8 byte có vai trò khác nhau. Không suy ra firmware đã giải mã preview.
2. Byte +28 điều khiển vòng lặp gọi 2a9c34 từ vị trí 168. Bước kế tiếp 88 hoặc 160 tùy bit cao của word đầu. Cả ba mẫu có một lượt và word tại 168 bằng 0. 2a9c4c duyệt 10 nhóm, mỗi cặp đếm/offset cách 8 byte từ +176. 2a9ca2 đọc mục 16 byte, dùng +8 và +12 tính biên, phân nhánh theo nhóm. Kiểm tra lại cả 30 vị trí bảng theo tổng số mục trước đó. Dữ liệu vật lý theo 0, 7, 2, 3 và chia hết cho 4 trong ba mẫu. Chưa chứng minh đây là quy tắc phổ quát.
3. +172 bằng +32 trong cả ba. Thấy đường đọc +32 độc lập với bản sao. Không kết luận có thể bỏ hoặc thay đổi bản sao.

| Nhóm [W0.8](GEN2_PACKAGE_BUILDER.md) | Trạng thái | Thiếu để xác minh |
|---|---|---|
| header_identity | UNKNOWN | Quy tắc cấp ID, độ dài và xử lý trùng |
| header_flags | UNKNOWN | Ý nghĩa đầy đủ của cờ và biến thể ngoài vòng lặp quan sát được |
| directory_word | UNKNOWN | Ngữ nghĩa word +4 trong mục, cả 246 đều 0 |
| placement_tail | UNKNOWN | Tám byte cuối vị trí và mục trống |
| binding_defaults | UNKNOWN | Khoảng cách, giá trị đặc biệt và dữ liệu vắng |
| weekday_epoch | UNKNOWN | Chỉ mục đầu tuần thực tế |
| preview_policy | UNKNOWN | Kích thước cho phép, yêu cầu về +172 và kiểm tra khi kích hoạt |
| integrity_rules | UNKNOWN | Toàn vẹn cấp gói, phiên bản và xử lý lỗi ngoài kiểm tra khi truyền |


## Truyền, đăng ký và kích hoạt

```text
ProbeWatch     pre-install -> truyền -> ACK -> chờ thông báo kết thúc
                              |                  |
                              |   thời điểm so với đăng ký và chọn chưa rõ
image1         kiểm tra đầu -> đọc descriptor -> đăng ký RAM nếu đủ điều kiện
                                                  |
               xử lý tải thành công -> nhánh cập nhật ID hoặc lưu tạm
                                                  |
               chọn ID trong RAM -> khởi tạo mặt -> khung đầu chưa quan sát
                         |
                         +-> thời điểm ghi ID bền vững chưa biết

Gỡ theo ID     tìm nút -> yêu cầu chọn nút lân cận -> dọn tài nguyên -> tháo nút
```

Các hàng là quan sát riêng. Chưa nối toàn bộ sự kiện bất đồng bộ thành một vết chạy.

- **Truyền và cài.** [Mã upstream](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/src/mass_transfer.py) ghi chú tạo entry lúc pre-install 4/4. Hàm watchface_push có thể tiếp tục khi thiếu phản hồi bước này. Sau truyền nó chờ 4/5 khi thành công và trả ACK truyền. Không thấy tùy chọn chỉ lưu chờ duyệt. ACK không xác nhận finish, xuất hiện trong danh sách hay render thành công. [Xiaomi](https://www.mi.com/global/support/faq/details/KA-484708/) mô tả tải và đồng bộ để thay mặt, cùng thao tác chọn trên đồng hồ. Chưa có cam kết cài mà giữ mặt cũ.
- **Kiểm tra.** 29c682 gọi 2a9b8c kiểm tra bốn byte đầu. Kết quả sai chuyển tới 29c6f2, đặt cờ và rẽ khỏi nhánh thành công. Có khả năng phân biệt header ở bước này. Chưa xác minh việc hủy toàn bộ thay đổi, kiểm tra từng pixel, bộ nhớ hay chạy thử mọi widget trước chọn.
- **Đăng ký.** Trong nhánh 189f48 có kiểm tra đầu ở 2a939c, kiểm tra marker cuối slot ở 16b0a8, rồi xử lý qua 132774, 2a992c và 2a9650 khi đủ điều kiện. Nhánh thêm mới nối nút RAM ở 2a9702–2a9710. Có đường xử lý mục trùng. Marker quản lý slot nằm ngoài khái niệm EOF của tệp. Chưa xác định thời điểm UI hiển thị hoặc lưu bền danh mục so với 4/5.
- **Chọn.** d436a gọi 189f48 rồi d438c gọi 12ef50 trên nhánh loại 2. Đường d48be gọi đăng ký có điều kiện, d48e0 cũng đến 12ef50. Hàm này đọc ID hiện tại rồi kiểm tra trạng thái và loại theo 19e6a0. Một nhánh lưu tạm trong RAM ở 12efa4–12efba. Nhánh khác qua 12f026 → 101e3c, có hai đường gọi setter 198d00 tại 101f00 và 101f1c. Chưa chứng minh loại 2 áp dụng cho mặt thường. Ba mẫu có word +168 bằng 0, khác điều kiện phân loại 2 của 2a9bf4. Không thể coi nhánh lưu tạm là API staging hoặc khẳng định mọi mặt tự kích hoạt.
- **Render và lưu.** Đường khởi tạo W0.10 gọi setter trước callback. Có cập nhật 16 byte cho khóa 0x8017 và đánh dấu thay đổi, chưa xác minh commit bền vững hay giao dịch chỉ hoàn tất sau khung đầu. Đọc preview, trình chọn mặt và [render offline](GEN2_OFFLINE_RENDERER.md) đều chưa chứng minh có preflight trên HyperOS.
- **Gỡ và rollback.** [Xiaomi](https://www.mi.com/global/support/faq/details/KA-484706/) hỗ trợ gỡ khi đồng hồ còn dùng được, bảo vệ mặt mặc định. Tại 168ea8, nếu ID khớp và +72 khác 0, 168ede gọi setter với nút kế hoặc trước rồi mới dọn qua 2a9724. Không thấy so sánh ID đích với ID hiện tại trong đoạn này. Chưa xác định caller cho mặt chưa kích hoạt hoặc bảo đảm giữ mặt mặc định. Không có bằng chứng rollback tự động trước lỗi vẽ.

## Rủi ro và điều kiện dừng

| Sự cố | Hậu quả có thể có | Bằng chứng còn cần |
|---|---|---|
| Đứt truyền | Entry hoặc dữ liệu dở | Xác nhận dọn dở và mặt cũ không đổi |
| Header sai | Nhánh báo lỗi, có thể đã tạo entry | Hủy giao dịch trước thay ID |
| Giải nén lỗi | Dữ liệu không đọc được sau đăng ký | Kiểm tra hết khung trước chọn |
| Render lỗi | Mất UI sau khi setter chạy | Xác nhận khung an toàn trước commit |
| Thiếu bộ nhớ | Khởi tạo dở | Giới hạn thực và đường xử lý cấp phát lỗi |
| Reboot sau chọn | Nạp lại cùng mặt lỗi | ID an toàn qua reboot |
| Bootloop | Nhánh W0.12 có thể dọn nhiều vùng | Recovery độc lập không reset |
| Mất Bluetooth pairing iPhone | Phiên không nối lại | Bảo toàn bond trên cả hai phía |
| Mất liên kết Mi Fitness | Yêu cầu erase sector 0x134f4000 khi đủ cổng W0.12 | Chứng cứ giữ bản ghi và xác thực |
| Mất dữ liệu sức khỏe | Có đường ghi mặc định dữ liệu ngày | Bảo toàn lịch sử và đồng bộ |

## Mô hình chính sách offline

Đã chạy 15/15 kiểm tra Python dưới đây. Đây là thứ tự bảo thủ do WristNav yêu cầu, không mô tả chính xác firmware. Chỉ kiểm tra chuỗi sự kiện giả, không chạy parser trên gói lỗi. MODEL_ONLY không cấp quyền triển khai.

```python
def assess(events):
    required = ("transfer", "finish", "register", "preflight", "consent",
                "select", "render", "persist")
    for i, event in enumerate(events):
        if event in {"reboot", "loop", "binding_loss", "bond_loss", "daily_reset"}:
            return "RECOVERY_UNKNOWN"
        if i >= len(required) or event != required[i]:
            return "STOP"
    return "MODEL_ONLY" if len(events) == len(required) else "INCOMPLETE"

start = ["transfer", "finish", "register"]
chosen = start + ["preflight", "consent", "select"]
assert assess(start) == "INCOMPLETE"
assert assess(chosen + ["render", "persist"]) == "MODEL_ONLY"
for trace in (["transfer_error"], ["transfer", "header_error"],
              ["transfer", "register"], start + ["select"],
              start + ["decode_error"], start + ["oom"],
              chosen + ["render_error"], chosen + ["persist"]):
    assert assess(trace) == "STOP"
for event in ("reboot", "loop", "binding_loss", "bond_loss", "daily_reset"):
    assert assess(chosen + [event]) == "RECOVERY_UNKNOWN"
```

## Quyết định

- **GO offline** khi có mẫu stock truy xuất nguồn gốc và được phép kiểm tra. Tái đánh giá parser theo biến thể trước khi kiểm tra từng tài nguyên. Giữ nguyên ngưỡng và cảnh báo hiện có.
- **NO-GO** truyền, cài, kích hoạt, gỡ thử và W1.0. Cần đồng thời chứng minh gói WristNav tương thích, phương thức cài được hỗ trợ, bảo toàn [Mi Fitness trên iPhone](PROBEWATCH_MIFITNESS_COEXISTENCE.md), có phục hồi phần mềm không factory reset, không mất dữ liệu và được người dùng duyệt riêng. Không dựa vào nhánh xử lý reset để thay thế recovery.

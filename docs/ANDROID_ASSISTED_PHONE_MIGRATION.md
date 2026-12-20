# W0.17a — Official Phone Migration & iPhone Reconnection Investigation

20/12/2026 · Redmi Watch 5 Active M2351W1 · Global n65agl HyperOS V2.2.111 · Profile 3651 · 320 × 385 · iPhone chính và Redmi Note 9 Pro Android 12 hỗ trợ · 0 đồng

**NO-GO cho chuyển điện thoại thật, cài đặt và W1.0.** Xiaomi công bố cách chuyển cùng tài khoản và bảo toàn dữ liệu cá nhân. Chưa có bằng chứng bảo toàn bond iPhone, nội dung cài thêm và khả năng phục hồi không reset khi chuyển hai chiều. Firmware có đường xử lý sự kiện điện thoại mới yêu cầu xóa các bản ghi BLE. Không thể dựa vào việc đăng nhập cùng tài khoản để bảo đảm iPhone tự nối lại.

## Hai chiều theo tài liệu chính thức

Đây là mô hình đối chiếu, không phải hướng dẫn thao tác. Giữ nguyên trạng thái iPhone hiện tại.

- [Xiaomi Việt Nam KA-488153](https://www.mi.com/vn/support/faq/details/KA-488153/) và [Xiaomi Malaysia KA-484673](https://www.mi.com/my/support/faq/details/KA-484673/) mô tả cùng chức năng **Kết nối điện thoại mới** trong phần hệ thống của đồng hồ, kết hợp **Thêm thiết bị** trong Mi Fitness trên máy đích. Hãng công bố giữ dữ liệu cá nhân khi tài khoản không đổi. Đổi tài khoản dẫn tới khôi phục cài đặt gốc và xóa dữ liệu chưa đồng bộ. Đây là tài liệu theo dòng Active, không có cặp phiên bản iOS/Android hoặc bản dựng V2.2.111 cụ thể.
- [Xiaomi Global KA-484663](https://www.mi.com/global/support/faq/details/KA-484663/) xác nhận **Unpair trong Mi Fitness** trên cả hai nền tảng dẫn tới khôi phục cài đặt gốc và xóa dữ liệu đồng hồ. Loại bỏ hoàn toàn. **Quên thiết bị** trong Bluetooth iOS tác động tới bản ghi tin cậy của điện thoại. Cũng loại bỏ theo phạm vi hiện tại.
- [FAQ Xiaomi KA-483511](https://www.mi.com/my/support/faq/details/KA-483511/) mô tả hai nền tảng, ghép nối iOS, quyền thông báo, đồng bộ và cuộc gọi. Mục xử lý sự cố 32 phân biệt BT và BLE trên iOS. Android có thể gộp chúng trong một tên. Số tên hiển thị không cho biết số bond lưu trong đồng hồ.

| Trạng thái | Diễn giải theo tài liệu | Điều chưa chứng minh |
|---|---|---|
| iPhone → Redmi Note 9 Pro | Cùng tài khoản, Mi Fitness chính thức trên Android là bên nhận. Phiên iPhone bị ngắt theo cảnh báo của đồng hồ. | Chưa biết thời điểm mất tin cậy với iPhone, mất thông báo trong khoảng chuyển hoặc khả năng quay lui nếu ghép nối dở dang. |
| Android → iPhone cũ | Mô hình thận trọng coi iPhone là máy đích lần nữa, với luồng thêm thiết bị và xác nhận Bluetooth iOS theo FAQ. | Chưa có xác nhận rằng iPhone cũ được nhận lại khi còn bản ghi Bluetooth trước đó, hoặc chỉ cần ngắt Android là đủ. |
| iPhone hoạt động trở lại | Cần kiểm tra riêng phiên Mi Fitness, đồng bộ hai chiều, thông báo, cuộc gọi BT và nội dung cài. | Kết nối radio hoặc tên thiết bị trong ứng dụng không xác nhận cả chuỗi. Không giả định có hai phiên song song. |

## Bằng chứng tĩnh mới trên V2.2.111

Đã kiểm tra lại SHA-256 của image1 giải nén theo [M2.1](QJS_RUNTIME_RESEARCH.md). Quy ước từ [M2.3](RPK_RUNTIME_REGISTRATION_RESEARCH.md) và [W0.12](BOOTLOOP_RECOVERY_DEEP_INVESTIGATION.md). Số hex ngắn là offset image1, cộng `0x12026000` để lấy địa chỉ ánh xạ. Dùng Python và ARM objdump Thumb, chỉ đọc. Không nạp hoặc chạy firmware, không có RAM hoặc dữ liệu cá nhân của người dùng.

### Từ cảnh báo giao diện đến xử lý sự kiện

**VERIFIED tĩnh.** Ba cặp chuỗi Anh/Việt cùng vị trí tương đối trong bảng ngôn ngữ xác nhận ba ngữ cảnh riêng.

| Ngữ cảnh | Offset EN / VI | Phạm vi |
|---|---|---|
| Mục kết nối điện thoại mới | 3152bc / 4025b9 | Tên chức năng |
| Xác nhận chuyển | 313e7e / 4000e1 | Cảnh báo ngắt điện thoại hiện tại |
| Điện thoại gắn tài khoản khác | 313ed1 / 400212 | Cảnh báo yêu cầu đặt lại đồng hồ |

Không suy ra xóa bond từ lời cảnh báo ngắt kết nối. Truy vết riêng hai phía gửi và nhận cho thấy rủi ro sau.

```text
Nhánh BLE có log CONNECT_NEW_PHONE_MODE
258868 → 2588ba (0xc007) → 16261c → RAM tương ứng 525560
    → kiểm tra cờ và chuyển qua 51f7c4, phụ thuộc bên nhận sự kiện

Nhánh nhận, nếu loại 1 và mã nội bộ 0xc007
948bc → 9490a → 94a3c → 94aac[6] → 94ea0 → 2fe54
    ├─ 2fe5c–2fe66 → 19cbcc → 19cc00  ghi lại bản ghi liên kết
    └─ 2fe7a → 178b4c → 178bae → 1845fc  yêu cầu lưu bảng bond đã dọn
94ea4 → 19ffb8 → 94eb6  đọc cờ, log CONNECT_NEW_PHONE_ENTER_IND
```

- **VERIFIED tĩnh.** 2588ba nạp 49159, tức 0xc007. Đích Thumb 0x20067599 của 16261c ánh xạ tới 525560. Cờ tại 525566 và danh sách nhận có điều kiện trong 51f7c4 ngăn kết luận sự kiện luôn tới phía xử lý. Mã nội bộ này không phải đặc tả giao thức điện thoại.
- **VERIFIED tĩnh.** Bảng TBH 948bc chọn 9490a cho loại 1. Mã 0xc007 khác giá trị so sánh 0xa802, đến 94a3c. Sau khi trừ 0xc001, phần tử 6 tại 94abc bằng 0x1f8, cho đích 94ea0. Lệnh gọi 2fe54 nằm **trước** log ở 94eb6. Hàm xóa hai byte đầu và 100 byte tiếp của cấu trúc liên kết trong RAM rồi gọi 19cbcc. Hàm này yêu cầu ghi 168 byte tại cùng vị trí [W0.12](BOOTLOOP_RECOVERY_DEEP_INVESTIGATION.md) đã xác định. 19ffb8 đọc lại byte đầu trong RAM. Chưa rõ dữ liệu nào được ghi bù sau ghép nối.
- **VERIFIED tĩnh.** 178b4c duyệt ba vị trí của bảng quản lý BLE. 178b76–178ba8 đặt ưu tiên về 0 và xóa các vùng 7, 28, 16 và 16 byte mỗi vị trí bằng hàm tương ứng 523ff8. 1845fc sao chép cấu trúc 214 byte và gọi hàm lưu tại 184614, có mã trả về. Đây là bằng chứng yêu cầu lưu, chưa chứng minh ghi thành công. Đường ghép nối thành công d5506 → 2a43c8 có các nhánh cập nhật bản ghi cũ, dùng chỗ trống hoặc thay thế. Khả năng chứa ba vị trí không bảo đảm giữ một vị trí cho iPhone.
- **VERIFIED tĩnh.** Nhánh thao tác khác tại 94bb0 nhận mã 0xc805. Các trường hợp 1 và 2 đi tới thao tác trên vùng cách 0x30000 byte so với bản ghi liên kết. Không gộp các thao tác này với việc xóa toàn bộ đồng hồ.
- **HYPOTHESIS có rủi ro cao.** Nếu chuyển điện thoại đi qua nhánh nhận trên và không có khôi phục bản ghi, bond BLE cũ có thể mất hiệu lực dù tài khoản Xiaomi giữ nguyên. **UNKNOWN** về điều kiện từ nút xác nhận tới phát sự kiện, việc phân phối lúc chạy, bond BT gọi điện, dữ liệu phía iPhone và chính sách tạo lại khóa của Mi Fitness. Không có bằng chứng mọi lần chuyển đều xóa bond, hoặc có thể tự khôi phục sau lỗi.

### Kiểm tra có thể lặp lại

Đoạn Python 3 dưới đây đã chạy cục bộ trên bản trích xuất đúng hash. Nó đối chiếu đích bảng nhảy, địa chỉ RAM theo scatter và vị trí bản dịch. Các điều kiện và thao tác ghi nêu trên được đọc riêng trong hợp ngữ. Không đưa OTA vào Git hoặc CI.

```python
from hashlib import sha256
from pathlib import Path
from struct import unpack_from

img = Path("build/w010/image1.bin").read_bytes()
assert sha256(img).hexdigest() == "3b903d064de7e82b9237900d6e6760a52fb606748226b4914a787b201fd803b2"

def half(i):
    return unpack_from("<H", img, i)[0]

def target(pc, index):
    assert half(pc) == 0xe8df and half(pc + 2) in (0xf010, 0xf011)
    return pc + 4 + 2 * half(pc + 4 + 2 * index)

assert target(0x948bc, 1) == 0x9490a
assert target(0x94aac, 0xc007 - 0xc001) == 0x94ea0
assert target(0x94ad4, 0xc805 - 0xc802) == 0x94bb0
src, dst, size, _ = unpack_from("<4I", img, 0x49bee8)
for address, expected in [(0x20067599, 0x525560), (0x20066031, 0x523ff8)]:
    delta = (address & ~1) - dst
    assert 0 <= delta < size and src - 0x12026000 + delta == expected
for en, vi in [(0x47948c, 0x494aec), (0x4794a0, 0x494b00), (0x4791b0, 0x494810)]:
    assert vi - en == 12 * 0x2488
    print([hex(unpack_from("<I", img, p)[0] - 0x12026000) for p in (en, vi)])
```

## Đối chiếu nguồn và giới hạn

- **Tài khoản, bond, phiên, khóa.** Liên kết tài khoản thuộc hệ sinh thái Xiaomi. Bond là bản ghi tin cậy được lưu cho cặp thiết bị. Phiên là kết nối hiện hành có thể ngắt và tạo lại. Khóa xác thực ứng dụng có vòng đời riêng. Chưa thấy tài liệu Xiaomi xác nhận giữ hay cấp lại khóa sau chuyển cùng tài khoản. Không truy xuất vật liệu xác thực.
- [ProbeWatch, phiên](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/session.md#L19-L24) mô tả khác biệt giữa ghép PC trực tiếp với reset hoặc unbind. [Mã client](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/src/xiaomi_client.py#L498-L633) có luồng mở và đóng phiên. Không thấy phép so sánh khóa trước và sau chức năng chính thức chuyển điện thoại. [Gadgetbridge](https://gadgetbridge.org/basics/pairing/huami-xiaomi-server/) cảnh báo mất hiệu lực khóa trong những luồng khác. [Mục Active](https://gadgetbridge.org/gadgets/wearables/xiaomi/#redmi-watch-5-active) có cờ experimental. Không ngoại suy cho lần chuyển này.
- [ProbeWatch, cài mặt](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/watchface-installers.md) có báo cáo phần cứng 2.2.111 cho mặt thường. [W0.11](PROBEWATCH_MIFITNESS_COEXISTENCE.md) chưa xác nhận trở về iPhone. [EasyFace](https://github.com/m0tral/EasyFace/blob/b3255e12246181a6287329221f3bed51411d9ba8/README.md) liệt kê Active/Lite. [MiWatchLuaWatchfaces](https://github.com/m0tral/MiWatchLuaWatchfaces/tree/5af6e14ea92830a394c88dc04f76ceef697a6ded/_NonLuaModels/RedmiWatch5_Active) có mẫu NON LUA. Không có phép đối chiếu nội dung trước và sau vòng chuyển trong các tài liệu này.
- **Cộng đồng.** Rà soát issue công khai của ba repo trên theo “new phone”, “iPhone”, “2.2.111” cùng “Mi Fitness”, và tìm báo cáo chuyển máy theo tên Active bằng tiếng Việt, Anh và Nga. Chưa tìm thấy ca ghi đủ M2351W1 Global V2.2.111, cùng tài khoản, hai chiều, trạng thái bond, nội dung tùy chỉnh và dịch vụ sau khi quay lại. Không dùng trải nghiệm của model khác để nâng mức bằng chứng.
- [W0.15a](SCRIPTABLE_WATCHFACE_RUNTIME.md) chưa xác nhận runtime mặt lập trình. [W0.16a](NATIVE_NAVIGATION_DISCOVERY.md) chưa xác nhận đích nhận tuyến. Dù chuyển máy thành công, khả năng cài Gen2, chạy mặt QJS/Lua, cài RPK và nhận dữ liệu realtime vẫn là bốn câu hỏi riêng.

## Ma trận nghiệm thu

VERIFIED gắn với nguồn ghi trong từng dòng. HYPOTHESIS là suy luận có điều kiện. UNKNOWN là thiếu dữ liệu. UNSUPPORTED là chưa có căn cứ để chấp nhận bảo đảm đó. Không có thử nghiệm trên cặp thiết bị của người dùng.

| Điều kiện | Mức | Bằng chứng và phần còn thiếu |
|---|---|---|
| Chuyển cùng tài khoản, giữ dữ liệu cá nhân | VERIFIED theo Xiaomi | Có quy trình chính thức cho Active. Không có danh sách từng loại dữ liệu hay xác nhận giữ nguyên cùng bản ghi liên kết nội bộ. |
| iPhone → Android không reset | HYPOTHESIS | FAQ chung cho phép đổi máy cùng tài khoản. Chưa xác nhận riêng iPhone → Note 9 Pro với V2.2.111. |
| Android → iPhone không reset | HYPOTHESIS | Cùng cơ chế có thể áp dụng. Bản ghi Bluetooth cũ và lỗi ghép lại là trở ngại. |
| Giữ tài khoản Xiaomi | VERIFIED theo tài liệu | Dùng lại cùng tài khoản là điều kiện chính thức. Trạng thái liên kết phía máy chủ xuyên suốt hai lượt là UNKNOWN. |
| Giữ nguyên Bluetooth bond iPhone | UNSUPPORTED | Có đường xóa bảng BLE. Chưa biết kết quả ghi và bond cuộc gọi. Không hứa giữ nguyên. |
| Giữ nguyên khóa xác thực | UNKNOWN | Không có đối chứng riêng cho chuyển cùng tài khoản. Không suy từ khóa phiên, reset hoặc ghép PC. |
| Toàn bộ sức khỏe và dữ liệu chưa đồng bộ | UNKNOWN | Cam kết dữ liệu cá nhân là cơ sở thuận lợi. Còn thiếu đối chiếu lịch sử, phần chưa đồng bộ, khoảng trống và bản ghi trùng khi quay lại. |
| Cấu hình đồng hồ | UNKNOWN | Thiếu đối chiếu báo thức, quyền, cài đặt cuộc gọi và thông báo riêng từng điện thoại. |
| Watchface tùy chỉnh | UNKNOWN | Chưa chứng minh tệp còn trên đồng hồ, mặt còn được chọn, hiển thị trong Mi Fitness iOS và gỡ được. |
| Ứng dụng cài thêm | UNKNOWN | Chưa có mẫu ứng dụng bên thứ ba cài và chạy được trên đích để kiểm tra tính tồn tại. |
| iPhone tự kết nối lại | UNSUPPORTED | FAQ xử lý sự cố 34 nêu trường hợp cần quên thiết bị rồi ghép lại. Không xác nhận tự nối sau chuyển hai chiều. |
| Khôi phục đồng bộ | UNKNOWN | Cần dữ liệu mới và lịch sử nhất quán trong Mi Fitness sau khi trở về, không chỉ trạng thái online. |
| Khôi phục thông báo | UNKNOWN | [Xiaomi KA-484694](https://www.mi.com/global/support/faq/details/KA-484694/) nêu xử lý riêng cho iOS. Thiếu bằng chứng nhận thông báo mới và phục hồi quyền. |
| Khôi phục cuộc gọi | UNKNOWN | FAQ 32 phân biệt hai kết nối. Cần bằng chứng nhận, gọi và âm thanh hai chiều độc lập với đồng bộ. |
| Phục hồi không reset, không mất bond | UNSUPPORTED | FAQ 33 nêu tình huống phải dùng biện pháp ngoài giới hạn dự án. Không có bảo đảm rollback. |

## Điều kiện dừng và mở lại

**Blocker quyết định.** [Xiaomi KA-483511, xử lý sự cố 33–34](https://www.mi.com/my/support/faq/details/KA-483511/) nêu tình huống ghép lỗi sau khi chọn kết nối điện thoại mới và tắt/bật lại đồng hồ. Biện pháp được nêu là khôi phục cài đặt gốc. Trường hợp riêng iOS không nối lại được có khuyến nghị quên các kết nối Bluetooth gồm cả cuộc gọi rồi liên kết lại. [KA-485391](https://www.mi.com/uk/support/faq/details/KA-485391/) cũng có các biện pháp ngoài phạm vi. Không kết luận mọi lỗi đều bắt buộc reset. Chưa có lối quay lui an toàn cho trường hợp này.

- **Trước chuyển:** giữ trạng thái hiện tại. Không thử rồi mới kiểm tra khả năng cứu hộ. Nếu gặp yêu cầu đổi tài khoản, reset, quên thiết bị hoặc xóa liên kết thì dừng. Không lấy việc đồng bộ trước đó làm bảo đảm khôi phục.
- **Cần bổ sung:** tài liệu hãng hoặc báo cáo đã ẩn danh đúng model và firmware về vòng chuyển hai chiều cùng tài khoản, xử lý gián đoạn trước/sau xác nhận, khả năng phục hồi không xóa dữ liệu, trạng thái BLE và BT, dữ liệu chưa đồng bộ, cấu hình, nội dung và dịch vụ. Không cần khóa hoặc định danh riêng.
- **Thay đổi điều kiện phải duyệt riêng:** nếu chỉ có thể giữ tài khoản và dữ liệu bằng cách thay bond rồi ghép lại iPhone, phương án đó thay đổi yêu cầu giữ nguyên ghép nối trước đây. Cần người dùng duyệt riêng sự thay đổi này và mọi thử nghiệm thực tế. Không coi nghiệm thu nghiên cứu là đồng ý.
- **GO** cho tổng hợp bằng chứng công khai offline. **NO-GO** cho thao tác thiết bị và W1.0. Hướng Android được ưu tiên nghiên cứu trước W2.0. Dừng ở W0.17a, chưa mở W0.17b/c/d. Không tải mod, đăng nhập, thay đổi iOS, ghép nối, truyền gói hoặc can thiệp firmware. Chi phí 0 đồng.

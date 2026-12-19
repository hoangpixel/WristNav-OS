# F4.2 — Bản nháp câu hỏi kỹ thuật

**Trạng thái: chờ người dùng duyệt, chưa gửi.** Khi duyệt, có thể dùng hỗ trợ Xiaomi Việt Nam và kênh kỹ thuật công khai của OpenSiFli. Các bản nháp chỉ dùng tên sản phẩm, model và phiên bản phần mềm. [Xiaomi Việt Nam](https://www.mi.com/vn/support/) · [OpenSiFli](https://github.com/OpenSiFli).

## Xiaomi Việt Nam — M2351W1 V2.2.111: tài liệu phần cứng và phục hồi stock

Chào bộ phận kỹ thuật Xiaomi,

Tôi đang đánh giá tính khả thi của giao diện dẫn đường thử nghiệm cho Redmi Watch 5 Active M2351W1, hiện chạy Xiaomi HyperOS V2.2.111. Xin hỗ trợ xác nhận các thông tin sau hoặc chuyển câu hỏi đến bộ phận phù hợp.

1. Có tài liệu công khai cho mã revision bo mạch và cách đối chiếu revision hoặc nhánh firmware từ thông tin trong menu Giới thiệu, SKU hoặc nhãn ngoài không? LTAM608 trong EU DoC ứng với revision nào, nếu có thể công bố?
2. Xiaomi có BSP hoặc chương trình dành cho bên thứ ba để triển khai image được ủy quyền trên model này không? Nếu có, xin hướng dẫn điều kiện, cơ chế xác thực và phạm vi hỗ trợ đối với bản retail.
3. Nếu ứng dụng firmware không boot, trung tâm ủy quyền có thể phục hồi firmware stock trên **cùng bo mạch** không? Xin cho biết cách tra đúng vùng, phiên bản có thể phục hồi, chính sách với dữ liệu và hiệu chuẩn, chi phí dự kiến, và trường hợp nào phải thay bo mạch.
4. Gói OTA 2.2.111 có manifest công khai cho biết vùng được cập nhật không? Có bộ recovery hoặc tài liệu service chính thức riêng cho model và revision tương ứng không?

Cảm ơn bộ phận kỹ thuật.

## OpenSiFli — SF32LB523 deployment and factory recovery documentation

Hello OpenSiFli team,

I am evaluating a navigation UI for the Redmi Watch 5 Active (Xiaomi M2351W1, HyperOS V2.2.111). Our RT-Thread/LVGL proof of concept links with SiFli SDK v2.5.2 on both `eh-lb523_hcpu` and `eh-lb523_dual_hcpu`. We are looking for supported procedures and documentation for the retail board.

1. Is there a public BSP, board identifier or published reference for the retail M2351W1? Is there an official mapping from the observed SF32LB523L marking to an orderable package and revision?
2. Which documents describe supported production and service access for an SF32LB523 device, including UART download, serial debug or SWD authorization? Is there a supported way to determine whether a given OEM board exposes these interfaces without attempting access?
3. For an OEM-secured product whose application does not boot, what supported recovery path can a service provider use, and which steps require the OEM's authorization or signed stock image?
4. Is there a published example or checklist for restoring all required stock regions on a supported SF32LB523 board while preserving calibration and unit-specific provisioning? Can you identify which portions of that process require a Xiaomi-provided manifest or service documentation?

Thank you for any public references or the appropriate support contact.

## Xiaomi Vela — ứng dụng bên thứ ba trên Redmi Watch 5 Active

Bản nháp M1, chưa gửi.

Hello Xiaomi Vela developer support,

We are evaluating a small navigation display app for the retail Redmi Watch 5 Active Global (M2351W1, Xiaomi HyperOS V2.2.111) while retaining stock HyperOS and the existing Mi Fitness pairing.

1. Does this exact retail model and firmware support third-party Xiaomi Vela Quick App RPK packages? If so, which public compatibility matrix or SDK release lists it, and does support vary by market?
2. Which supported channel allows developers to install, launch, update and uninstall a test app on this model? Please specify account eligibility, app review or signing requirements, the supported Mi Fitness version and phone OS, and whether the existing pairing can be retained.
3. If the firmware exposes a Dynamic App runtime, is this a separately supported developer platform? Is there an official SDK, package specification, or application lifecycle documentation for this model?
4. Is there a supported companion API for delivering small navigation updates from iOS? If the API is currently limited to Android or specific partner programs, which SDK and permissions apply?

Thank you for any official documentation or an appropriate support contact.

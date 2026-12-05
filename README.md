# Voltrace

**Voltrace** là tựa game 3D góc nhìn thứ nhất (FPS) kết hợp giải đố và hành động sinh tồn trong bối cảnh một trạm nghiên cứu bỏ hoang, được phát triển bằng **Unreal Engine 5.8** và **C++**.

Kho mã nguồn này là dự án thực hành kiến trúc lập trình game chuyên sâu (quản lý vòng đời Actor, Reflection, Enhanced Input, Line Trace, AI nhận diện, quản lý bộ nhớ và tối ưu hiệu năng) hướng tới một bản dựng hoàn chỉnh dài 15–30 phút.

- **Repository:** [github.com/KZeyrox45/Voltrace](https://github.com/KZeyrox45/Voltrace)
- **Engine:** Unreal Engine 5.8 (C++ / Blueprint)
- **IDE & Toolchain:** Visual Studio 2026 (MSVC), Windows 10/11 SDK, Git LFS

---

## Tổng quan lối chơi & Hệ thống kỹ thuật

- **Bối cảnh:** Trạm nghiên cứu bị bỏ hoang với cốt truyện dẫn dắt qua các thiết bị đầu cuối (terminal) và ghi chú môi trường.
- **Vũ khí thí nghiệm (2 chế độ bắn):**
  - **Chế độ Xung điện (Pulse):** Sử dụng Line Trace để kích hoạt công tắc mạch điện từ xa và làm tê liệt drone tuần tra.
  - **Chế độ Đẩy (Kinetic):** Tác động xung lực vật lý để di chuyển vật cản và giải đố không gian.
- **Hệ thống kẻ địch:**
  - **Tháp súng cố định (Turret):** Phát hiện mục tiêu kết hợp góc nhìn hình nón (tích vô hướng vector) và kiểm tra tầm nhìn thẳng (Line Trace).
  - **Drone tuần tra:** Điều khiển hành vi bằng máy trạng thái (State Machine).
- **Cấu trúc màn chơi:** 5–7 phòng giải đố liên kết tuần tự với độ khó tăng dần.

---

## Yêu cầu hệ thống & Hướng dẫn Build

### Yêu cầu môi trường
- **Unreal Engine 5.8** (cài đặt qua Epic Games Launcher).
- **Visual Studio 2026** với workload *Game development with C++* và Windows SDK.
- **Git** và **Git LFS** (bắt buộc để tải đầy đủ các file nhị phân `.uasset` và `.umap`).

### Các bước cài đặt và chạy dự án
1. Clone repository kèm dữ liệu Git LFS:
   ```bash
   git lfs install
   git clone [https://github.com/KZeyrox45/Voltrace.git](https://github.com/KZeyrox45/Voltrace.git)
   cd Voltrace
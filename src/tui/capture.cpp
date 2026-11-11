#include "capture.hpp"
#include <stdexcept>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "media_config.hpp"
#include <algorithm>
#include <dshow.h>
#include <memory>
#include <windows.h>
#endif

namespace nova {
#ifdef _WIN32
namespace {
struct ReleaseCom {
  void operator()(IUnknown *value) const { value->Release(); }
};
template <class T> using ComPtr = std::unique_ptr<T, ReleaseCom>;

std::vector<CaptureChoice> devices(bool audio) {
  if (FAILED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED)))
    throw std::runtime_error("Windows aygıt listesi açılamadı.");
  struct ComApartment {
    ~ComApartment() { CoUninitialize(); }
  } apartment;
  ICreateDevEnum *raw_enumerator = nullptr;
  if (FAILED(CoCreateInstance(CLSID_SystemDeviceEnum, nullptr,
                              CLSCTX_INPROC_SERVER, IID_ICreateDevEnum,
                              reinterpret_cast<void **>(&raw_enumerator))))
    throw std::runtime_error("DirectShow aygıt listesi açılamadı.");
  ComPtr<ICreateDevEnum> enumerator(raw_enumerator);
  IEnumMoniker *raw_devices = nullptr;
  const auto category =
      audio ? CLSID_AudioInputDeviceCategory : CLSID_VideoInputDeviceCategory;
  const auto result =
      enumerator->CreateClassEnumerator(category, &raw_devices, 0);
  if (result == S_FALSE)
    return {};
  if (FAILED(result))
    throw std::runtime_error("DirectShow aygıtları okunamadı.");
  ComPtr<IEnumMoniker> entries(raw_devices);
  IBindCtx *raw_context = nullptr;
  if (FAILED(CreateBindCtx(0, &raw_context)))
    throw std::runtime_error("DirectShow aygıt kimlikleri okunamadı.");
  ComPtr<IBindCtx> context(raw_context);

  std::vector<CaptureChoice> choices;
  IMoniker *raw_device = nullptr;
  while (entries->Next(1, &raw_device, nullptr) == S_OK) {
    ComPtr<IMoniker> device(raw_device);
    LPOLESTR display = nullptr;
    if (FAILED(device->GetDisplayName(context.get(), nullptr, &display)))
      continue;
    std::unique_ptr<wchar_t, decltype(&CoTaskMemFree)> identifier(
        display, CoTaskMemFree);
    IPropertyBag *raw_bag = nullptr;
    if (FAILED(device->BindToStorage(nullptr, nullptr, IID_IPropertyBag,
                                     reinterpret_cast<void **>(&raw_bag))))
      continue;
    ComPtr<IPropertyBag> bag(raw_bag);
    struct Property {
      VARIANT value{};
      ~Property() { VariantClear(&value); }
    } name;
    if (FAILED(bag->Read(L"FriendlyName", &name.value, nullptr)) ||
        name.value.vt != VT_BSTR || !name.value.bstrVal)
      continue;
    auto id = media_example::text(std::filesystem::path(identifier.get()));
    // FFmpeg separates DirectShow inputs with ':' and normalizes moniker names.
    std::replace(id.begin(), id.end(), ':', '_');
    choices.push_back(
        {media_example::text(std::filesystem::path(name.value.bstrVal)),
         (audio ? "audio=" : "video=") + id, "dshow"});
  }
  return choices;
}

BOOL CALLBACK add_window(HWND hwnd, LPARAM parameter) {
  if (!IsWindowVisible(hwnd) || IsIconic(hwnd) || hwnd == GetConsoleWindow() ||
      (GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_TOOLWINDOW))
    return TRUE;
  wchar_t title[512]{};
  if (!GetWindowTextW(hwnd, title, int(std::size(title))))
    return TRUE;
  DWORD pid = 0;
  GetWindowThreadProcessId(hwnd, &pid);
  auto handle = reinterpret_cast<std::uintptr_t>(hwnd);
  auto &choices = *reinterpret_cast<std::vector<CaptureChoice> *>(parameter);
  try {
    choices.push_back({media_example::text(std::filesystem::path(title)),
                       "hwnd=" + std::to_string(handle), "gdigrab", handle,
                       pid});
  } catch (...) {
    return FALSE;
  }
  return TRUE;
}
} // namespace
#endif

bool CaptureChoice::available() const {
#ifdef _WIN32
  if (window) {
    auto hwnd = reinterpret_cast<HWND>(window);
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    return pid != 0 && pid == process && IsWindowVisible(hwnd) &&
           !IsIconic(hwnd);
  }
#endif
  return true;
}

std::vector<CaptureChoice> capture_choices(const std::string &kind) {
#ifdef _WIN32
  if (kind == "microphone" || kind == "webcam")
    return devices(kind == "microphone");
  if (kind == "screen")
    return {{"Tüm ekranlar", "desktop", "gdigrab"}};
  if (kind == "window") {
    std::vector<CaptureChoice> choices;
    if (!EnumWindows(add_window, reinterpret_cast<LPARAM>(&choices)))
      throw std::runtime_error("Açık pencereler listelenemedi.");
    return choices;
  }
#else
  (void)kind;
#endif
  return {};
}
} // namespace nova

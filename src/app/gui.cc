#include "app/gui.h"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
// Only for HasWaitingInput(). The public header does not offer this.
#include <imgui_internal.h>

namespace chess2d {
namespace {

constexpr float kFontSize = 17.0F;

void ApplyStyle(float scale) {
  ImGui::StyleColorsDark();
  ImGuiStyle& style = ImGui::GetStyle();
  style.WindowPadding = {16, 16};
  style.ItemSpacing = {8, 10};
  style.FramePadding = {8, 7};
  style.FrameRounding = 4;
  style.WindowRounding = 0;
  style.WindowBorderSize = 0;
  style.Colors[ImGuiCol_WindowBg] = {0.10F, 0.12F, 0.15F, 1.0F};
  // Empty check boxes must stand out from the panel.
  style.Colors[ImGuiCol_FrameBg] = {0.22F, 0.26F, 0.32F, 1.0F};
  // Text behind a box must not shine through.
  style.Colors[ImGuiCol_PopupBg] = {0.05F, 0.06F, 0.08F, 1.0F};
  style.FontSizeBase = kFontSize;
  style.ScaleAllSizes(scale);
  style.FontScaleDpi = scale;
}

}  // namespace

std::unique_ptr<Gui> Gui::Create(const Window& window) {
  ImGui::CreateContext();
  // Do not write a settings file into the player's current folder.
  ImGui::GetIO().IniFilename = nullptr;
  ImGui::GetIO().Fonts->AddFontDefaultVector();
  ImGui_ImplGlfw_InitForOpenGL(window.handle(), /*install_callbacks=*/true);
  if (!ImGui_ImplOpenGL3_Init("#version 330 core")) {
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    return nullptr;
  }
  // Only works after the lines above have registered the window.
  const float scale = ImGui_ImplGlfw_GetContentScaleForWindow(window.handle());
  ApplyStyle(scale);
  return std::unique_ptr<Gui>(new Gui(scale));
}

Gui::Gui(float scale) : scale_(scale) {}

Gui::~Gui() {
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();
}

void Gui::BeginFrame() {
  ImGui_ImplOpenGL3_NewFrame();
  ImGui_ImplGlfw_NewFrame();
  ImGui::NewFrame();
}

void Gui::Render() {
  ImGui::Render();
  ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

std::optional<Point> Gui::MousePosition() const {
  if (!ImGui::IsMousePosValid()) return std::nullopt;
  const ImVec2 position = ImGui::GetMousePos();
  return Point{position.x, position.y};
}

bool Gui::WasPressedOutsidePanels() const {
  return !ImGui::GetIO().WantCaptureMouse &&
         ImGui::IsMouseClicked(ImGuiMouseButton_Left);
}

bool Gui::WasReleased() const {
  return ImGui::IsMouseReleased(ImGuiMouseButton_Left);
}

bool Gui::IsDragging() const {
  return ImGui::IsMouseDragging(ImGuiMouseButton_Left);
}

bool Gui::HasWaitingInput() const {
  return !ImGui::GetCurrentContext()->InputEventsQueue.empty();
}

}  // namespace chess2d

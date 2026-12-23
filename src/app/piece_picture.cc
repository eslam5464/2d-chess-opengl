#include "app/piece_picture.h"

#include <imgui.h>

#include "render/board_mesh.h"
#include "render/piece_mesh.h"

namespace chess2d {
namespace {

// A piece leaves some of its square empty.
constexpr float kPicturePerLine = 1.4F;
constexpr float kCornerRounding = 0.15F;

ImU32 ToImGuiColor(Rgb color) {
  return ImGui::ColorConvertFloat4ToU32(
      {color.red, color.green, color.blue, 1.0F});
}

}  // namespace

void DrawPiece(ImDrawList& draw_list, const Piece& piece, Point top_left,
               float square_size) {
  Mesh mesh;
  AddPiece(mesh, piece, top_left, square_size);

  // Dear ImGui would soften the edge of every triangle, which shows as thin
  // lines inside the piece. The window already smooths edges.
  const ImDrawListFlags flags = draw_list.Flags;
  draw_list.Flags &= ~ImDrawListFlags_AntiAliasedFill;
  const std::vector<Vertex>& corners = mesh.vertices();
  for (std::size_t i = 0; i + 2 < corners.size(); i += 3) {
    const Point a = corners[i].position;
    const Point b = corners[i + 1].position;
    const Point c = corners[i + 2].position;
    draw_list.AddTriangleFilled({a.x, a.y}, {b.x, b.y}, {c.x, c.y},
                                ToImGuiColor(corners[i].color));
  }
  draw_list.Flags = flags;
}

float PictureSize() { return ImGui::GetTextLineHeight() * kPicturePerLine; }

void PiecePictures(const std::vector<Piece>& pieces, float step) {
  if (pieces.empty()) return;

  const ImVec2 corner = ImGui::GetCursorScreenPos();
  const float size = PictureSize();
  const float width = size + step * static_cast<float>(pieces.size() - 1);
  ImGui::Dummy({width, size});
  // A long game has many pictures, most of them scrolled out of sight.
  if (!ImGui::IsItemVisible()) return;

  ImDrawList& draw_list = *ImGui::GetWindowDrawList();
  draw_list.AddRectFilled(corner, {corner.x + width, corner.y + size},
                          ToImGuiColor(kDarkSquare), size * kCornerRounding);
  float x = corner.x;
  for (const Piece& piece : pieces) {
    DrawPiece(draw_list, piece, {x, corner.y}, size);
    x += step;
  }
}

void PiecePicture(const Piece& piece) { PiecePictures({piece}, 0); }

}  // namespace chess2d

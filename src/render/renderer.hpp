#include <hyprland/src/render/OpenGL.hpp>
#include <hyprland/src/helpers/math/Math.hpp>

/*
 * projectBox rotates around the box center. Move the box so that rotation
 * leaves the hotspot on the same pixel, and scale stretch around that point.
 * The result is drawn with the normal tex pass. targetProjection stays untouched.
 */
void placeCursorBox(CBox& box, float rotation, Vector2D hotspot, float stretchAngle, Vector2D stretch);

/*
 * Draw a cursor tex pass with the current render context.
 * The box must already have been through placeCursorBox.
 */
void drawCursor(Render::CRenderContext& ctx, SP<Render::ITexture> tex, CBox box, CRegion damage, bool nearest);

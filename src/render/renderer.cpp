#include "renderer.hpp"

#include <hyprland/src/render/Renderer.hpp>

#include <cmath>

static Vector2D rotateCCW(const Vector2D& v, float rad) {
    const float c = std::cos(rad);
    const float s = std::sin(rad);
    return {v.x * c - v.y * s, v.x * s + v.y * c};
}

void placeCursorBox(CBox& box, float rotation, Vector2D hotspot, float stretchAngle, Vector2D stretch) {
    // Stretch magnitude is applied on the box axes, around the hotspot, so the
    // pointer tip does not move. projectBox only has one rotation, which is the
    // tilt; the stretch angle cannot be a second world-space axis on that path.
    (void)stretchAngle;

    if (stretch.x != 1.F || stretch.y != 1.F) {
        const Vector2D newSize{box.w * stretch.x, box.h * stretch.y};
        const Vector2D newHotspot{
            box.w == 0.F ? hotspot.x : hotspot.x / box.w * newSize.x,
            box.h == 0.F ? hotspot.y : hotspot.y / box.h * newSize.y,
        };
        box.translate(hotspot - newHotspot);
        box.w   = newSize.x;
        box.h   = newSize.y;
        hotspot = newHotspot;
    }

    if (rotation == 0.F)
        return;

    const Vector2D rel  = hotspot - box.size() / 2.F;
    const Vector2D spun = rotateCCW(rel, rotation);
    box.translate(rel - spun);
    box.rot = rotation;
}

void drawCursor(Render::CRenderContext& ctx, SP<Render::ITexture> tex, CBox box, CRegion damage, bool nearest) {
    const bool previousNearest    = ctx.m_data.useNearestNeighbor;
    ctx.m_data.useNearestNeighbor = nearest;
    g_pHyprRenderer->draw(ctx, CTexPassElement::SRenderData{.tex = tex, .box = box}, damage);
    ctx.m_data.useNearestNeighbor = previousNearest;
}

#include "CursorPassElement.hpp"
#include "renderer.hpp"

#include <hyprland/src/render/Renderer.hpp>

#include <algorithm>
#include <cmath>

using namespace Hyprutils::Utils;

CCursorPassElement::CCursorPassElement(const CCursorPassElement::SRenderData& data) : m_data(data) {
    placeCursorBox(m_data.box, m_data.box.rot, m_data.hotspot, m_data.stretchAngle, m_data.stretchMagnitude);
}

std::vector<UP<IPassElement>> CCursorPassElement::draw(Render::CRenderContext& ctx) {
    drawCursor(ctx, m_data.tex, m_data.box, ctx.m_data.damage, m_data.nearest);

    return {}; // no passes to be submitted later
}

bool CCursorPassElement::needsLiveBlur(Render::CRenderContext& ctx) {
    return false; // TODO?
}

bool CCursorPassElement::needsPrecomputeBlur(Render::CRenderContext& ctx) {
    return false; // TODO?
}

std::optional<CBox> CCursorPassElement::boundingBox(Render::CRenderContext& ctx) {
    const auto& box    = m_data.box;
    CBox        bounds = box;

    if (box.rot != 0.F) {
        const Vector2D center     = box.pos() + box.size() / 2.F;
        const float    c          = std::cos(box.rot);
        const float    s          = std::sin(box.rot);
        const Vector2D corners[4] = {
            box.pos(),
            box.pos() + Vector2D{box.w, 0.0},
            box.pos() + Vector2D{0.0, box.h},
            box.pos() + box.size(),
        };

        Vector2D mn = center;
        Vector2D mx = center;
        for (const auto& corner : corners) {
            const Vector2D d = corner - center;
            const Vector2D r{d.x * c - d.y * s, d.x * s + d.y * c};
            const Vector2D w = center + r;
            mn.x             = std::min(mn.x, w.x);
            mn.y             = std::min(mn.y, w.y);
            mx.x             = std::max(mx.x, w.x);
            mx.y             = std::max(mx.y, w.y);
        }

        bounds = CBox{mn, mx - mn};
    }

    if (!ctx.m_data.pMonitor)
        return bounds;

    return bounds.copy().scale(1.F / ctx.m_data.pMonitor->m_scale).round();
}

CRegion CCursorPassElement::opaqueRegion(Render::CRenderContext& ctx) {
    return {}; // TODO:
}

void CCursorPassElement::discard(Render::CRenderContext& ctx) {
    ;
}

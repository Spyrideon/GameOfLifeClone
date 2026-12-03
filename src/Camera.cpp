#include "Camera.h"

#include <algorithm>

void Camera::setViewportSize(const int width, const int height) {
    // a minimised window reports 0x0, avoid dividing by zero
    m_viewport_w = std::max(width, 1);
    m_viewport_h = std::max(height, 1);
}

void Camera::fit(const double world_x, const double world_y,
                 const double world_w, const double world_h) {
    m_center = {world_x + world_w / 2.0, world_y + world_h / 2.0};
    m_zoom = std::clamp(std::min(m_viewport_w / world_w, m_viewport_h / world_h),
                        MIN_ZOOM, MAX_ZOOM);
}

void Camera::pan(const double dx_screen, const double dy_screen) {
    m_center.x -= dx_screen / m_zoom;
    m_center.y -= dy_screen / m_zoom;
}

void Camera::zoomAt(const double factor, const double cursor_x, const double cursor_y) {
    const Vec2 anchor = screenToWorld(cursor_x, cursor_y);
    m_zoom = std::clamp(m_zoom * factor, MIN_ZOOM, MAX_ZOOM);
    // move the centre so that `anchor` lands under the cursor again
    m_center.x = anchor.x - (cursor_x - m_viewport_w / 2.0) / m_zoom;
    m_center.y = anchor.y - (cursor_y - m_viewport_h / 2.0) / m_zoom;
}

Vec2 Camera::screenToWorld(const double screen_x, const double screen_y) const {
    return {
        m_center.x + (screen_x - m_viewport_w / 2.0) / m_zoom,
        m_center.y + (screen_y - m_viewport_h / 2.0) / m_zoom
    };
}

Vec2 Camera::worldToScreen(const double world_x, const double world_y) const {
    return {
        (world_x - m_center.x) * m_zoom + m_viewport_w / 2.0,
        (world_y - m_center.y) * m_zoom + m_viewport_h / 2.0
    };
}

void Camera::viewProjection(float out[16]) const {
    // clip.x =  (world.x - center.x) * zoom * 2 / width
    // clip.y = -(world.y - center.y) * zoom * 2 / height
    const double sx =  2.0 * m_zoom / m_viewport_w;
    const double sy = -2.0 * m_zoom / m_viewport_h;

    std::fill(out, out + 16, 0.0f);
    out[0]  = static_cast<float>(sx);
    out[5]  = static_cast<float>(sy);
    out[10] = 1.0f;
    out[12] = static_cast<float>(-sx * m_center.x);
    out[13] = static_cast<float>(-sy * m_center.y);
    out[15] = 1.0f;
}

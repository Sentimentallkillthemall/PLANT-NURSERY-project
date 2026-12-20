#pragma once

#include "Nursery.h"
#include "imgui.h"
#include <GL/gl.h>
#include <string>
#include <string_view>
#include <vector>

class GuiUtils {
public:
    struct UpcomingEvent {
        std::string date;
        std::string title;
        std::string object;
        int daysLeft;
        std::string delayReason;
    };

    static std::string trimStr(const std::string& s);
    static std::string toLowerStr(std::string s);
    static ImVec4 statusColor(const std::string& s);
    static void coloredText(const std::string& s);
    static std::string varietyName(const Nursery& nursery, int id);
    static std::string locationName(const Nursery& nursery, int id);
    static std::string supplierName(const Nursery& nursery, int id);
    static std::string batchVarietyName(const Nursery& nursery, int batchId);
    static double varietyEffectivePrice(const Nursery& nursery, int varietyId);
    static void calcTextureUV(GLuint tex, float cardW, float cardH, ImVec2& uv0, ImVec2& uv1);
    static int daysBetween(std::string_view from, std::string_view to);
    static std::vector<UpcomingEvent> collectUpcomingEvents(const Nursery& nursery);
};

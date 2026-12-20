#include "GuiUtils.h"
#include <algorithm>
#include <cctype>
#include <cstdio>

std::string GuiUtils::toLowerStr(std::string s) {
    for (char& c : s) c = (char)std::tolower((unsigned char)c);
    return s;
}

std::string GuiUtils::trimStr(const std::string& s) {
    size_t b = 0;
    while (b < s.size() && std::isspace((unsigned char)s[b])) ++b;
    size_t e = s.size();
    while (e > b && std::isspace((unsigned char)s[e - 1])) --e;
    return s.substr(b, e - b);
}

ImVec4 GuiUtils::statusColor(const std::string& s) {
    if (s == "ГОТОВ К ПРОДАЖЕ" || s == "ГОТОВА К ПРОДАЖЕ" || s == "ЗДОРОВО" || s == "ВЫПОЛНЕН" || s == "ОТГРУЖЕН")
        return ImVec4(0.118f, 0.337f, 0.133f, 1.0f);
    if (s == "АДАПТАЦИЯ" || s == "В АДАПТАЦИИ" || s == "ПРИНЯТА")
        return ImVec4(0.541f, 0.325f, 0.0f, 1.0f);
    if (s == "КАРАНТИН" || s == "БОЛЕЕТ")
        return ImVec4(0.620f, 0.165f, 0.169f, 1.0f);
    if (s == "ЗАРЕЗЕРВИРОВАН" || s == "СОБРАН")
        return ImVec4(0.05f, 0.28f, 0.64f, 1.0f);
    if (s == "ПРОДАНО" || s == "СПИСАНО" || s == "РАСПРОДАНА" || s == "ОТМЕНЁН")
        return ImVec4(0.45f, 0.45f, 0.45f, 1.0f);
    return ImVec4(0.08f, 0.21f, 0.10f, 1.0f);
}

void GuiUtils::coloredText(const std::string& s) {
    ImGui::TextColored(statusColor(s), "%s", s.c_str());
}

std::string GuiUtils::varietyName(const Nursery& nursery, int id) {
    for (const auto& v : nursery.getVarieties()) if (v.getId() == id) return v.getName();
    return "—";
}
std::string GuiUtils::locationName(const Nursery& nursery, int id) {
    if (id == -1) return "не размещено";
    for (const auto& l : nursery.getLocations()) if (l.getId() == id) return l.getName();
    return "—";
}
std::string GuiUtils::supplierName(const Nursery& nursery, int id) {
    for (const auto& s : nursery.getSuppliers()) if (s.getId() == id) return s.getName();
    return "—";
}
std::string GuiUtils::batchVarietyName(const Nursery& nursery, int batchId) {
    for (const auto& b : nursery.getBatches()) {
        if (b.getId() == batchId) return varietyName(nursery, b.getVarietyId());
    }
    return "—";
}
double GuiUtils::varietyEffectivePrice(const Nursery& nursery, int varietyId) {
    for (auto* p : nursery.getPlants()) {
        if (p->getVarietyId() == varietyId) return p->effectivePrice(nursery.getCurrentDate());
    }
    for (const auto& v : nursery.getVarieties()) {
        if (v.getId() == varietyId) return v.getPrice();
    }
    return 0.0;
}

void GuiUtils::calcTextureUV(GLuint tex, float cardW, float cardH, ImVec2& uv0, ImVec2& uv1) {
    uv0 = ImVec2(0.0f, 0.0f);
    uv1 = ImVec2(1.0f, 1.0f);
    float targetAspect = cardW / cardH;
    float srcAspect = 1.0f;
    int tw = 0;
    int th = 0;
    glBindTexture(GL_TEXTURE_2D, tex);
    glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_WIDTH, &tw);
    glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_HEIGHT, &th);
    if (tw > 0 && th > 0) srcAspect = (float)tw / (float)th;
    if (srcAspect > targetAspect) {
        float crop = targetAspect / srcAspect;
        float off = (1.0f - crop) * 0.5f;
        uv0.x = off;
        uv1.x = off + crop;
    } else {
        float crop = srcAspect / targetAspect;
        float off = (1.0f - crop) * 0.5f;
        uv0.y = off;
        uv1.y = off + crop;
    }
}

int GuiUtils::daysBetween(std::string_view from, std::string_view to) {
    if (from.size() < 10 || to.size() < 10) return 0;
    auto toDays = [](std::string_view d) {
        int y = std::stoi(std::string(d.substr(0, 4)));
        int m = std::stoi(std::string(d.substr(5, 2)));
        int day = std::stoi(std::string(d.substr(8, 2)));
        static const int cum[] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
        int leap = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
        int days = y * 365 + y / 4 - y / 100 + y / 400 + cum[m - 1] + day;
        if (leap && m > 2) ++days;
        return days;
    };
    return toDays(to) - toDays(from);
}

std::vector<GuiUtils::UpcomingEvent> GuiUtils::collectUpcomingEvents(const Nursery& nursery) {
    std::vector<UpcomingEvent> events;
    const std::string& today = nursery.getCurrentDate();

    for (const auto& b : nursery.getBatches()) {
        if (b.getStatus() == "РАСПРОДАНА" || b.getStatus() == "ГОТОВА К ПРОДАЖЕ") continue;
        const Variety* var = nullptr;
        for (const auto& v : nursery.getVarieties()) {
            if (v.getId() == b.getVarietyId()) { var = &v; break; }
        }
        if (!var) continue;
        bool lightMismatch = false;
        bool typeMismatch = false;
        bool hasPlaced = false;
        for (auto* p : nursery.getPlants()) {
            if (p->getBatchId() != b.getId() || p->getStatus() != "АДАПТАЦИЯ") continue;
            for (const auto& loc : nursery.getLocations()) {
                if (loc.getId() == p->getLocationId()) {
                    hasPlaced = true;
                    if (!loc.fitsLight(var->getLightRequirement())) lightMismatch = true;
                    if (!var->fitsLocationType(loc.getType())) typeMismatch = true;
                    break;
                }
            }
        }
        double factor = 1.0;
        if (lightMismatch) factor *= 0.7;
        if (typeMismatch) factor *= 0.8;
        int effectiveDays = static_cast<int>(var->getAdaptationDays() / factor + 0.5);
        auto ready = b.readyDate(effectiveDays);
        int left = daysBetween(today, ready);
        std::string object = "Партия " + std::to_string(b.getId()) + " · " + var->getName();
        std::string title = "Партия готова";
        std::string delayReason;
        if (!hasPlaced) {
            title = "Партия без места";
            object += " · растения не размещены";
        } else if (effectiveDays > var->getAdaptationDays()) {
            title = "Партия задерживается";
            char buf[512];
            snprintf(buf, sizeof(buf),
                     "Партия %d (%s) задерживается в адаптации.\n"
                     "Норма сорта: %d дн., с учётом места: %d дн. (задержка +%d дн.).",
                     b.getId(), var->getName().c_str(), var->getAdaptationDays(), effectiveDays,
                     effectiveDays - var->getAdaptationDays());
            delayReason = buf;
            if (lightMismatch) {
                delayReason += "\nОсвещённость места ниже требуемой сортом (нужна: ";
                delayReason += var->getLightRequirement();
                delayReason += ").";
            }
            if (typeMismatch) {
                delayReason += "\nТип места не совпадает с рекомендуемым сортом (нужен: ";
                delayReason += var->getPreferredLocation();
                delayReason += ").";
            }
        }
        events.push_back({ready, title, object, left, delayReason});
    }

    for (const auto& o : nursery.getOrders()) {
        if (o.getStatus() == "ВЫПОЛНЕН" || o.getStatus() == "ОТМЕНЁН") continue;
        if (o.getDueDate().empty()) continue;
        int left = daysBetween(today, o.getDueDate());
        bool overdue = o.isOverdue(today);
        events.push_back({o.getDueDate(),
                          overdue ? "Заказ просрочен" : "Срок заказа истекает",
                          "Заказ " + std::to_string(o.getId()) + " · " + o.getClientName(),
                          left});
    }

    for (auto* p : nursery.getPlants()) {
        if (p->getHealth() != "КАРАНТИН") continue;
        events.push_back({today, "Растение в карантине",
                          "Растение " + std::to_string(p->getId()) + " · " + varietyName(nursery, p->getVarietyId()),
                          0});
    }

    for (const auto& l : nursery.getLocations()) {
        if (l.getCapacity() <= 0) continue;
        double frac = (double)l.getOccupied() / (double)l.getCapacity();
        if (frac < 0.9) continue;
        char buf[256];
        snprintf(buf, sizeof(buf), "Место заполнено на %.0f%%: %s (%d/%d)",
                 frac * 100.0, l.getName().c_str(), l.getOccupied(), l.getCapacity());
        events.push_back({today, "Место почти заполнено", buf, 0});
    }

    for (const auto& s : nursery.getSuppliers()) {
        if (s.getTotalPlants() < 10 || s.defectRate() <= 0.2) continue;
        char buf[256];
        snprintf(buf, sizeof(buf), "Поставщик: %s (%.0f%%)",
                 s.getName().c_str(), s.defectRate() * 100.0);
        events.push_back({today, "Высокий брак", buf, 0});
    }

    for (const auto& b : nursery.getBatches()) {
        if (b.getStatus() == "РАСПРОДАНА") continue;
        int remaining = 0;
        for (auto* p : nursery.getPlants()) {
            if (p->getBatchId() == b.getId() && p->getStatus() != "ПРОДАНО" && p->getStatus() != "СПИСАНО") ++remaining;
        }
        if (remaining <= 0 || remaining > 2) continue;
        events.push_back({today, "Партия почти распродана",
                          "Партия " + std::to_string(b.getId()) + " · осталось " + std::to_string(remaining),
                          0});
    }

    std::sort(events.begin(), events.end(), [](const UpcomingEvent& a, const UpcomingEvent& b) {
        if (a.date != b.date) return a.date < b.date;
        return a.daysLeft < b.daysLeft;
    });
    return events;
}


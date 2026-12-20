#include "Plant.h"

Plant::Plant(int id_, int vId, int bId, int lId, double pr, int aM,
    const std::string &hp, const std::string &stat) : id(id_),
    varietyId(vId), batchId(bId), locationId(lId), price(pr), ageMonths(aM),
    health(hp), status(stat) {} 


void Plant::printInfo() const{
    std::cout << "ID:" << id << '\n' << "Variety ID: " << varietyId << '\n'
    << "Batch ID: " << batchId << '\n' << "Location ID" << locationId << '\n'
    << "Price: " << price << '\n' << "Age Months: " << ageMonths << '\n'
    << "Health: " << health << '\n' << "Status: " << status;
}

Plant::~Plant() = default;

void Plant::writeTo(std::ostream& os) const {
    os << id << ' ' << varietyId << ' ' << batchId << ' ' << locationId << ' '
       << price << ' ' << ageMonths << ' ' << '"' << health << '"' << ' ' << '"' << status << '"';
}

std::string Plant::careInstructions() const {
    return "Общий уход: полив по мере высыхания почвы, защита от прямых солнечных лучей.";
}

bool Plant::isSellable(const std::string& currentDate) const {
    (void)currentDate;
    return status == "ГОТОВ К ПРОДАЖЕ" && health == "ЗДОРОВО";
}

double Plant::requiredSpace() const {
    return 1.0;
}

bool Plant::needsAttention(const std::string& currentDate) const {
    (void)currentDate;
    return health == "КАРАНТИН";
}

double Plant::effectivePrice(const std::string& currentDate) const {
    (void)currentDate;
    return price;
}

bool Plant::quarantine() {
    if (status == "ПРОДАНО" || status == "СПИСАНО") return false;
    health = "КАРАНТИН";
    return true;
}

bool Plant::releaseFromQuarantine() {
    if (health != "КАРАНТИН") return false;
    health = "ЗДОРОВО";
    return true;
}

bool Plant::markSold() {
    if (status != "ЗАРЕЗЕРВИРОВАН" || health != "ЗДОРОВО") return false;
    status = "ПРОДАНО";
    return true;
}

bool Plant::operator==(const Plant& other) const {
    return id == other.id;
}

bool Plant::operator<(const Plant& other) const {
    return ageMonths < other.ageMonths;
}


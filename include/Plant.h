#pragma once

#include <string>
#include <iostream>

class Plant{
protected:
    int id, varietyId, batchId, locationId;
    double price;
    int ageMonths;
    std::string health, status;
public:
    Plant(int id,  int vId,  int bId,  int lId, 
     double pr,  int aM, const std::string &hp, const std::string &stat);

    virtual ~Plant();

    virtual void printInfo() const;
    virtual std::string careInstructions() const;
    virtual std::string getType() const = 0;
    virtual void writeTo(std::ostream& os) const;
    virtual bool isSellable(const std::string& currentDate) const;
    virtual double requiredSpace() const;
    virtual bool needsAttention(const std::string& currentDate) const;
    virtual double effectivePrice(const std::string& currentDate) const;


    bool quarantine();
    bool releaseFromQuarantine();
    bool markSold();

    friend std::ostream& operator<<(std::ostream& os, const Plant& p) {
        os << p.id << ';' << p.varietyId << ';' << p.batchId << ';' << p.locationId << ';'
           << p.price << ';' << p.ageMonths << ';' << p.health << ';' << p.status;
        return os;
    }

    friend std::istream& operator>>(std::istream& is, Plant& p) {
        auto readSep = [&is]() {
            if (char sep = '\0'; !(is >> sep) || sep != ':') is.setstate(std::ios::failbit);
            return static_cast<bool>(is);
        };
        auto readNonNegative = [&is](auto& value) {
            if (!(is >> value)) return false;
            if (value < 0) { is.setstate(std::ios::failbit); return false; }
            return true;
        };
        bool ok = (is >> p.id) && readSep() && (is >> p.varietyId) && readSep() && (is >> p.batchId) && readSep() &&
                  (is >> p.locationId) && readSep() && readNonNegative(p.price) && readSep() &&
                  readNonNegative(p.ageMonths) && readSep() && (is >> p.health) && readSep() && (is >> p.status);
        (void)ok;
        return is;
    }

    bool operator==(const Plant& other) const;
    bool operator<(const Plant& other) const;

    int getId() const { return id; }
    int getVarietyId() const { return varietyId; }
    int getBatchId() const { return batchId; }
    int getLocationId() const { return locationId; }
    double getPrice() const { return price; }
    int getAgeMonths() const { return ageMonths; }
    const std::string& getHealth() const { return health; }
    const std::string& getStatus() const { return status; }
    void setLocationId(int l) { locationId = l; }
    void setHealth(const std::string& h) { health = h; }
    void setStatus(const std::string& s) { status = s; }


};
#include <string>

class CTile {
private:
    int _price;
    std::string _name;
    int _owner_id; // -1 if no owner

public:
    virtual ~CTile() = 0;
};
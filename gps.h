#ifndef GPS_H    
#define GPS_H

#include <string>
#include <vector>
#include <fcntl.h>
#include <unistd.h>

constexpr size_t TIME_FIELD = 0;
constexpr size_t LATITUDE_FIELD = 1;
constexpr size_t LATITUDE_DIRECTION_FIELD = 2;
constexpr size_t LONGITUDE_FIELD = 3;
constexpr size_t LONGITUDE_DIRECTION_FIELD = 4;

class Gps {
    private:
    int gpsFd;
    void sendATCommand(int fd, const std::string& command);
    bool validatefd(int fd, const char* device);
    public:
    void initGPS();
    void readGPS();
    std::string getField(const std::string& gpsData, const std::vector<size_t>& commaPos, size_t field);
    void reformatData(const std::string& gpsData);
    void signalStrength();
};

#endif
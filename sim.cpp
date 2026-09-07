#include <iostream>
#include "sim.h"
#include <fcntl.h>
#include <unistd.h>
#include <string>
#include <vector>

Sim::Sim(const char* gpsPort, const char* cellPort){
    gpsFd = open(gpsPort, O_RDWR);
    if(!(validatefd(gpsFd, gpsPort))) return;
    cellFd = open(cellPort, O_RDWR);
    if(!(validatefd(cellFd, cellPort))) return;
    
    initGPS();

    //command sets port to listen for incoming messages 
    //sendATCommand(fd_two, "AT+CNMI=2,2,0,0,0");
    //turn off echo mode ternimal
    sendATCommand(cellFd, "ATE0");

}
bool Sim::validatefd(int fd, const char* device){
    if(fd == -1){
        std::cerr << "failed to open: " << device << "\n";
        return false;
    }
    return true;
}
void Sim::initGPS(){
    //ATcommands to start up gps stream 
    sendATCommand(gpsFd, "AT+CGNSPWR=1");
    sendATCommand(gpsFd, "AT+CGNSTST=1");
}
void Sim::sendATCommand(int fd, const std::string& command){
    std::string cmd = command + "\r\n";
    write(fd, cmd.c_str(), cmd.size());
}
std::string Sim::getField(const std::string& gpsData, const std::vector<size_t>& commaPos, size_t field){
   
    return gpsData.substr(commaPos[field] + 1, (commaPos[field + 1] - commaPos[field]) - 1);
}
void Sim::reformatData(const std::string& gpsData){
    std::vector<size_t> commaPos = {};
    for (size_t i = 0; i < gpsData.length(); i++){
        if (gpsData[i] == ','){
            commaPos.push_back(i);
        }
    }
    std::string time = getField(gpsData, commaPos, TIME_FIELD);
    std::string latitude = getField(gpsData, commaPos, LATITUDE_FIELD);
    std::string latitudeDirection = getField(gpsData, commaPos, LATITUDE_DIRECTION_FIELD);
    std::string longitude = getField(gpsData, commaPos, LONGITUDE_FIELD);
    std::string longitudeDirection = getField(gpsData, commaPos, LONGITUDE_DIRECTION_FIELD);
    std::cout << "Time: " << time << std::endl; 
    std::cout << "Latitude: " << latitude << std::endl; 
    std::cout << "Latitude Direction: " << latitudeDirection << std::endl;
    std::cout << "Longitude Direction: " << longitudeDirection << std::endl;
}
void Sim::readGPS(){
    bool foundGNGGA = false;
    char temp[256];
    std::string data;
    int bytesRead = 0;
    std::size_t end;
    std::size_t start;
    std::cout << "Here is the coordinates" << std::endl;

    while(!(foundGNGGA)){
        bytesRead = read(gpsFd, temp, 256);
        data.append(temp, bytesRead);
        if(data.find("$GNGGA") != std::string::npos){
            start = data.find("$GNGGA");
            end = data.find("\n", start);
            foundGNGGA = true;
            break;
        }
    }
    std::string location = data.substr(start, end - start);
    reformatData(location); 

}
void Sim::sendSMS(std::string phoneNumber, std::string message){
    char ctrlZ = 0x1A;
    std::string command = "AT+CMGS=\"" + phoneNumber + "\"";
    sendATCommand(cellFd,"AT+CMGF=1");
    usleep(300000);
    sendATCommand(cellFd, command);
    write(cellFd, message.c_str(), message.size());
    write(cellFd, &ctrlZ, 1);
}
void Sim::signalStrength(){
    sendATCommand()
}
std::string Sim::readReturnSMS(){
    char buff[256] = {0};             
    int n = read(cellFd, buff, 256);   
    if (n > 0) {
        return std::string(buff, n);   // only use the actual bytes read
    }
    return "";
}


//read bytes function 
int main(int argc, char const *argv[])
{
    Sim messenger("/dev/ttyUSB2", "/dev/ttyUSB3");

    int numOfMessages = 15;

    messenger.sendSMS("+12064464557", "This is an automated message to inform you that your device has been compromised.");
    sleep(3);
    for (size_t i = 0; i < numOfMessages; i++)
    {
        messenger.sendSMS("+12064464557", "nigger");
        std::cout << "message sent: " << i << std::endl; 
        sleep(2);
    }
    
    
    return 0;
}


//check for signal quality
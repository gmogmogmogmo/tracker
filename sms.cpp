#include <iostream>
#include "sms.h"
#include <fcntl.h>
#include <unistd.h>
#include <string>
#include <vector>

Sms::Sms(const char* cellPort){
    cellFd = open(cellPort, O_RDWR);
    sleep(1);
    if(!validatefd(cellFd, cellPort)) return;
}
bool validatefd(int fd, const char* cellPort){
    if(fd = -1){
        std::cerr << "Failed to open: " << cellPort << std::endl;
        return false;
    }
    else {
        std::cout << "Successfully opened: " << cellPort << std::endl;
        return true;
    }
}


void Sms::sendATCommand(int fd, const std::string& command){
    std::string cmd = command + "\r\n";
    write(fd, cmd.c_str(), cmd.size());
}
void Sms::sendSMS(std::string phoneNumber, std::string message){
    char ctrlZ = 0x1A;
    std::string command = "AT+CMGS=\"" + phoneNumber + "\"";
    //put into text mode
    sendATCommand(cellFd,"AT+CMGF=1");
    usleep(300000);
    sendATCommand(cellFd, command);
    write(cellFd, message.c_str(), message.size());
    write(cellFd, &ctrlZ, 1);
}
void Sms::signalStrength(){
    // sendATCommand()
}

std::string Sms::readReturnSMS(){
    char buff[256] = {0};             
    int n = read(cellFd, buff, 256);   
    if (n > 0) {
        return std::string(buff, n);   // only use the actual bytes read
    }
    return "";
}

int main(int argc, char const *argv[])
{
    Sms message("/dev/ttyUSB2");

    // Sms message()

    // int numOfMessages = 15;

    // messenger.sendSMS("+12064464557", "This is an automated message to inform you that your device has been compromised.");
    // sleep(3);
    // for (size_t i = 0; i < numOfMessages; i++)
    // {
    //     messenger.sendSMS("+12064464557", "nigger");
    //     std::cout << "message sent: " << i << std::endl; 
    //     sleep(2);
    // }
    
    
    // return 0;
}























//at commands to read a message 
// turn on text mode: AT+CMGF=1



//AT+CPMS? 
// How many messages have been used out of 10 total slots 


//receive 
//+CMTI: "SM",0
// message has been received. The number at the end is the slot 

//read message 
//AT+CMGR=0 (value is the position of message)

//delete message 
//AT+CMGD=0 (delete message at position)


///Ctrl+A, then Ctrl+C to turn off local echo mode 






//todo
//function: check for signal quality
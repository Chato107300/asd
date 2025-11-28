#ifndef SPOOFER_H
#define SPOOFER_H

#include <QString>

class Spoofer {
public:
    Spoofer();
    ~Spoofer();

    bool unlinkRockstarAccount();
    bool removeBans();
    bool spoofHardwareID();
    bool injectScript();

private:
    QString generateRandomID();
};

#endif // SPOOFER_H
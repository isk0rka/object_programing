#ifndef FOO_BUS_H
#define FOO_BUS_H

class FooBus
{
private:
    static FooBus* instance;
    FooBus();
    FooBus(const FooBus&);
    FooBus& operator=(const FooBus&);
public:
    static FooBus* getInstance();
    void emit(const char* msg);
    ~FooBus();
};

#endif
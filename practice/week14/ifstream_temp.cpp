#include <iostream>
#include <fstream>
using namespace std;

class TempData{
public:
    int hour;
    double temperature;
};

int main() {
    ifstream is("temp.txt");
    if (!is) {
        cerr << "파일 오픈에 실패하였습니다." << endl;
        exit(1);
    }

    vector<TempData> data;
    int hour;
    double temperature;
    while (is >> hour >> temperature) {
        data.push_back(TempData{hour, temperature});
    }
    for (TempData t : data){
        cout << t.hour << "시 : 온도 "<< t.temperature << endl;
    }
    return 0;
}
#include <iostream>
#include <string>
using namespace std;

class Time {
private:
    int hour;
    int minute;
public:
    Time(int h = 0, int m = 0) : hour(h), minute(m) {}

    int toMinutes() const {
        return hour * 60 + minute;
    }

    void show() const {
        if (hour < 10) cout << "0";
        cout << hour << ":";
        if (minute < 10) cout << "0";
        cout << minute;
    }
};

enum class SeatType { Standard, Quiet };

class StudySession {
private:
    int id;
    string name;
    SeatType type;
    Time startTime;
    Time endTime;
    bool finished;
public:
    StudySession(int recordId, const string& studentName, SeatType seatType, const Time& start)
        : id(recordId), name(studentName), type(seatType), startTime(start), endTime(), finished(false) {
    }

    StudySession(const StudySession& other) = default;

    int getId() const { return id; }
    string getName() const { return name; }
    void setName(const string& studentName) { name = studentName; }

    bool finish(const Time& end) {
        if (finished == true) {
            return false;
        }
        int startMinutes = startTime.toMinutes();
        int endMinutes = end.toMinutes();
        if (endMinutes <= startMinutes) {
            return false;
        }
        endTime = end;
        finished = true;
        return true;
    }

    bool isFinished() const { return finished; }

    int durationMinutes() const {
        if (finished == false) return 0;
        return endTime.toMinutes() - startTime.toMinutes();
    }

    int feeYuan() const {
        if (finished == false) return 0;
        int minutes = durationMinutes();

        int blocks = minutes / 30;
        int remainder = minutes % 30;
        if (remainder != 0) blocks = blocks + 1;

        int price = 2;
        if (type == SeatType::Quiet) price = 3;

        return blocks * price;
    }

    void show() const {
        cout << "编号: " << id << "  姓名: " << name << "  座位: ";
        if (type == SeatType::Standard) cout << "standard";
        else cout << "quiet";

        cout << "\n开始: ";
        startTime.show();

        if (finished == false) {
            cout << "\n状态: 使用中\n时长: 0 分钟  费用: 0 元\n";
            return;
        }

        cout << "\n结束: ";
        endTime.show();
        cout << "\n状态: 已结束\n时长: " << durationMinutes()
            << " 分钟  费用: " << feeYuan() << " 元\n";
    }
};

StudySession* findById(StudySession* a, int n, int id) {
    for (int i = 0; i < n; i++) {
        if (a[i].getId() == id) {
            return &a[i];
        }
    }
    return nullptr;
}

int countFinished(const StudySession* a, int n) {
    int cnt = 0;
    for (int i = 0; i < n; i++) {
        if (a[i].isFinished()) cnt++;
    }
    return cnt;
}

int totalFee(const StudySession* a, int n) {
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += a[i].feeYuan();
    }
    return sum;
}

void showSeats(int seats[2][3]) {
    for (int r = 0; r < 2; r++) {
        for (int c = 0; c < 3; c++) {
            cout << "[" << r << "," << c << "]="
                << (seats[r][c] == 1 ? "占用" : "空闲") << "  ";
        }
        cout << "\n";
    }
}

int countEmptySeats(int seats[2][3]) {
    int empty = 0;
    for (int r = 0; r < 2; r++) {
        for (int c = 0; c < 3; c++) {
            if (seats[r][c] == 0) empty++;
        }
    }
    return empty;
}

int main() {
    StudySession records[3] = {
        StudySession(101, "张同学",   SeatType::Standard, Time(8, 10)),
        StudySession(202, "李同学",   SeatType::Quiet,    Time(9, 0)),
        StudySession(303, "Chen Ming", SeatType::Standard, Time(10, 0))
    };
    int n = 3;

    Time t0;
    Time t1(8, 10);
    cout << "默认时间: "; t0.show(); cout << " (" << t0.toMinutes() << " 分钟)\n";
    cout << "08:10 时间: "; t1.show(); cout << " (" << t1.toMinutes() << " 分钟)\n\n";

    StudySession* p = findById(records, n, 101);
    if (p != nullptr) {
        p->finish(Time(9, 5));
    }

    p = findById(records, n, 202);
    if (p != nullptr) {
        p->finish(Time(10, 31));
    }

    p = findById(records, n, 999);
    cout << "查找编号 999: " << (p == nullptr ? "未找到(nullptr)\n" : "找到\n");

    cout << "\n===== 全部记录 =====\n";
    for (int i = 0; i < n; i++) {
        records[i].show();
        cout << "--------------------\n";
    }

    int finished = countFinished(records, n);
    cout << "已结束: " << finished << " 条\n";
    cout << "使用中: " << (n - finished) << " 条\n";
    cout << "总费用: " << totalFee(records, n) << " 元\n";

    cout << "\n空数组统计: 已结束 " << countFinished(records, 0)
        << " 条, 总费用 " << totalFee(records, 0) << " 元\n";

    StudySession backup(records[2]);
    backup.finish(Time(10, 30));
    cout << "\nbackup（复制自 303，独立对象）:\n";
    backup.show();
    cout << "原数组总费用不受 backup 影响，仍为: " << totalFee(records, n) << " 元\n";

    cout << "\n303 姓名读取: " << records[2].getName() << "\n";

    int seats[2][3] = {
        { 1, 0, 1 },
        { 0, 1, 0 }
    };
    cout << "\n===== 座位图（拓展B）=====\n";
    showSeats(seats);
    cout << "空闲座位数: " << countEmptySeats(seats) << "\n";

    return 0;
}

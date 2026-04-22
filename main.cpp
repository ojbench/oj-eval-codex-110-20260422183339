#include <bits/stdc++.h>
using namespace std;

class Date {
private:
    int _year;
    int _month;
    int _day;

    static bool isLeap(int y) {
        if (y % 400 == 0) return true;
        if (y % 100 == 0) return false;
        return y % 4 == 0;
    }

    static int daysInMonth(int y, int m) {
        static const int md[13] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
        if (m == 2) return md[m] + (isLeap(y) ? 1 : 0);
        return md[m];
    }

    static bool isValid(int y, int m, int d) {
        if (y < 1) return false;
        if (m < 1 || m > 12) return false;
        int dim = daysInMonth(y, m);
        if (d < 1 || d > dim) return false;
        return true;
    }

    static long long daysBeforeYear(int y) {
        long long y1 = y - 1;
        long long leaps = y1/4 - y1/100 + y1/400;
        return y1 * 365LL + leaps;
    }

    static long long daysBeforeMonth(int y, int m) {
        static const int md_accum[13] = {0,0,31,59,90,120,151,181,212,243,273,304,334};
        long long res = md_accum[m];
        if (m > 2 && isLeap(y)) res += 1;
        return res;
    }

    long long toSerial() const {
        return daysBeforeYear(_year) + daysBeforeMonth(_year, _month) + (_day - 1);
    }

    static Date fromSerial(long long n) {
        if (n < 0) n = 0; // clamp to 0001-01-01
        int lo = 1, hi = 1000000;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            long long dby = daysBeforeYear(mid+1);
            if (dby <= n) lo = mid + 1; else hi = mid;
        }
        int y = lo;
        if (daysBeforeYear(y) > n) y--;
        long long rem = n - daysBeforeYear(y);
        int m = 1;
        while (m <= 12) {
            int dim = daysInMonth(y, m);
            if (rem < dim) break;
            rem -= dim;
            ++m;
        }
        int d = (int)rem + 1;
        return Date(y, m, d);
    }

public:
    Date(): _year(1900), _month(1), _day(1) {}
    Date(int y, int m, int d) {
        if (isValid(y, m, d)) {
            _year = y; _month = m; _day = d;
        } else {
            _year = 1900; _month = 1; _day = 1;
        }
    }

    Date& operator++() {
        int dim = daysInMonth(_year, _month);
        if (_day < dim) {
            ++_day;
        } else {
            _day = 1;
            if (_month < 12) {
                ++_month;
            } else {
                _month = 1;
                ++_year;
            }
        }
        return *this;
    }

    Date operator++(int) {
        Date tmp = *this;
        ++(*this);
        return tmp;
    }

    Date& operator--() {
        if (_day > 1) {
            --_day;
        } else {
            if (_month > 1) {
                --_month;
            } else {
                _month = 12;
                --_year;
                if (_year < 1) { _year = 1; _month = 1; _day = 1; return *this; }
            }
            _day = daysInMonth(_year, _month);
        }
        return *this;
    }

    Date operator--(int) {
        Date tmp = *this;
        --(*this);
        return tmp;
    }

    Date operator+(long long days) const {
        long long n = toSerial() + days;
        return fromSerial(n);
    }

    Date operator-(long long days) const {
        long long n = toSerial() - days;
        return fromSerial(n);
    }

    long long operator-(const Date& other) const {
        long long a = toSerial();
        long long b = other.toSerial();
        long long diff = a - b;
        return diff >= 0 ? diff : -diff;
    }

    bool operator<(const Date& other) const {
        if (_year != other._year) return _year < other._year;
        if (_month != other._month) return _month < other._month;
        return _day < other._day;
    }

    void out() const { cout << _year << '-' << _month << '-' << _day << '\n'; }

    friend ostream& operator<<(ostream& os, const Date& d);
};

ostream& operator<<(ostream& os, const Date& d) {
    os << d._year << '-' << d._month << '-' << d._day;
    return os;
}

static void Test()
{
    int op;
    if (!(cin >> op)) return;
    int yy, mm, dd;
    if (op == 1 || op == 0)
    {
        Date d0;
        Date d1(2000, 2, 29);
        Date d2(1900, 2, 29);
        cout << d0 << '\n';
        cout << d1 << '\n';
        cout << d2 << '\n';
        //d0.out(); d1.out(); d2.out();
    }
    if (op == 2 || op == 0)
    {
        cin >> yy >> mm >> dd;
        Date d0(yy, mm, dd);
        for (int i=0;i<5;++i) cout << ++d0 << '\n'; //(++d0).out();
        for (int i=0;i<5;++i) cout << d0++ << '\n'; //(d0++).out();
        for (int i=0;i<5;++i) cout << d0-- << '\n'; //(d0--).out();
        for (int i=0;i<2;++i) cout << --d0 << '\n'; //(--d0).out();
        cout << d0 << '\n';
        //d0.out();
    }
    if (op == 3 || op == 0)
    {
        cin >> yy >> mm >> dd;
        Date d0(yy, mm, dd);
        cout << d0 + 100 << '\n';
        // (d0+100).out();
        cout << d0 - 1000 << '\n';
        // (d0-1000).out();
    }
    if (op == 4 || op == 0)
    {
        cin >> yy >> mm >> dd;
        Date d0(yy, mm, dd);
        Date d1(2020, 12, 21);
        cout << (d0 < d1) << '\n';
    }
    if (op == 5 || op == 0)
    {
        cin >> yy >> mm >> dd;
        Date d0(yy, mm, dd);
        Date d1(1912, 6, 23);
        cout << (d0 - d1) << '\n';
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Test();
    return 0;
}


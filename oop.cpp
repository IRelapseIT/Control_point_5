#include <iostream>

using namespace std;

class Figure {
protected:
    static double totalArea;

public:
    virtual double area() const = 0;
    virtual void show() const = 0;

    static double getTotalArea() {
        return totalArea;
    }
};

double Figure::totalArea = 0;

class Rectangle : public Figure {
private:
    double a;
    double b;

public:
    Rectangle(double a = 0, double b = 0) {
        this->a = a;
        this->b = b;
        totalArea += area();
    }

    double area() const override {
        return a * b;
    }

    void show() const override {
        cout << "Прямоугольник: ";
        cout << "a = " << a << ", b = " << b;
        cout << ", площадь = " << area() << endl;
    }
};

class Circle : public Figure {
private:
    double r;

public:
    Circle(double r = 0) {
        this->r = r;
        totalArea += area();
    }

    double area() const override {
        return 3.14 * r * r;
    }

    void show() const override {
        cout << "Круг: ";
        cout << "r = " << r;
        cout << ", площадь = " << area() << endl;
    }
};

class Triangle : public Figure {
private:
    double a;
    double h;

public:
    Triangle(double a = 0, double h = 0) {
        this->a = a;
        this->h = h;
        totalArea += area();
    }

    double area() const override {
        return a * h / 2;
    }

    void show() const override {
        cout << "Треугольник: ";
        cout << "a = " << a << ", h = " << h;
        cout << ", площадь = " << area() << endl;
    }
};

ostream& operator<<(ostream& out, const Figure* figure) {
    if (figure != nullptr) {
        figure->show();
    }
    return out;
}

template <class T>
class MySet {
private:
    static const int maxSize = 100;
    T data[maxSize];
    int size;

    bool contains(T value) const {
        for (int i = 0; i < size; i++) {
            if (data[i] == value) {
                return true;
            }
        }

        return false;
    }

    void addUnique(T value) {
        if (!contains(value) && size < maxSize) {
            data[size] = value;
            size++;
        }
    }

public:
    MySet() {
        size = 0;
    }

    MySet(T arr[], int n) {
        size = 0;

        for (int i = 0; i < n; i++) {
            addUnique(arr[i]);
        }
    }

    MySet operator+(const MySet& b) const {
        MySet result;

        for (int i = 0; i < size; i++) {
            result.addUnique(data[i]);
        }

        for (int i = 0; i < b.size; i++) {
            result.addUnique(b.data[i]);
        }

        return result;
    }

    bool operator<=(const MySet& b) const {
        for (int i = 0; i < size; i++) {
            if (!b.contains(data[i])) {
                return false;
            }
        }

        return true;
    }

    void show() const {
        cout << "Множество:" << endl;

        for (int i = 0; i < size; i++) {
            cout << data[i] << endl;
        }

        cout << endl;
    }
};

int main() {
    cout << "Множество действительных чисел" << endl;

    double arr1[6] = {1.5, 2.7, 3.1, 2.7, 4.8, 1.5};
    double arr2[4] = {2.7, 4.8, 9.2, 10.5};

    MySet<double> s1(arr1, 6);
    MySet<double> s2(arr2, 4);
    MySet<double> s3 = s1 + s2;

    cout << "s1:" << endl;
    s1.show();

    cout << "s2:" << endl;
    s2.show();

    cout << "s1 + s2:" << endl;
    s3.show();

    if (s1 <= s3) {
        cout << "s1 входит в s3" << endl;
    }
    else {
        cout << "s1 не входит в s3" << endl;
    }

    cout << endl;
    cout << "Геометрические фигуры" << endl;

    Rectangle r1(2, 5);
    Rectangle r2(3, 4);
    Circle c1(3);
    Triangle t1(6, 4);

    const Figure* figures1[4] = {&r1, &c1, &t1, &r1};
    const Figure* figures2[2] = {&r2, &c1};

    MySet<const Figure*> f1(figures1, 4);
    MySet<const Figure*> f2(figures2, 2);
    MySet<const Figure*> f3 = f1 + f2;

    cout << "f1:" << endl;
    f1.show();

    cout << "f2:" << endl;
    f2.show();

    cout << "f1 + f2:" << endl;
    f3.show();

    if (f1 <= f3) {
        cout << "f1 входит в f3" << endl;
    }
    else {
        cout << "f1 не входит в f3" << endl;
    }

    cout << endl;
    cout << "Суммарная площадь всех созданных фигур = ";
    cout << Figure::getTotalArea() << endl;

    return 0;
}

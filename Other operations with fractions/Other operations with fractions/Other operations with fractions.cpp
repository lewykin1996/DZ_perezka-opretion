#include <iostream>
#include <numeric> 

class Fraction
{
private:
	int numerator_;
	int denominator_;

	int gcd(int a, int b)
	{
		while (b != 0)
		{
			int t = b;
			b = a % b;
			a = t;
		}
		return abs(a);
	}

	void normalize()
	{
		int g = gcd(numerator_, denominator_);
		numerator_ /= g;
		denominator_ /= g;

		// знак только в числителе
		if (denominator_ < 0)
		{
			numerator_ = -numerator_;
			denominator_ = -denominator_;
		}
	}

public:
	Fraction(int numerator = 0, int denominator = 1)
		: numerator_(numerator), denominator_(denominator)
	{
		normalize();
	}

	// вывод
	void print() const
	{
		std::cout << numerator_ << "/" << denominator_;
	}

	// + 
	Fraction operator+(const Fraction& other) const
	{
		return Fraction(
			numerator_ * other.denominator_ + other.numerator_ * denominator_,
			denominator_ * other.denominator_);
	}

	// -
	Fraction operator-(const Fraction& other) const
	{
		return Fraction(
			numerator_ * other.denominator_ - other.numerator_ * denominator_,
			denominator_ * other.denominator_);
	}

	// *
	Fraction operator*(const Fraction& other) const
	{
		return Fraction(
			numerator_ * other.numerator_,
			denominator_ * other.denominator_);
	}

	// /
	Fraction operator/(const Fraction& other) const
	{
		return Fraction(
			numerator_ * other.denominator_,
			denominator_ * other.numerator_);
	}

	// унарный -
	Fraction operator-() const
	{
		return Fraction(-numerator_, denominator_);
	}

	// префикс ++
	Fraction& operator++()
	{
		numerator_ += denominator_;
		normalize();
		return *this;
	}

	// постфикс ++
	Fraction operator++(int)
	{
		Fraction temp = *this;
		++(*this);
		return temp;
	}

	// префикс --
	Fraction& operator--()
	{
		numerator_ -= denominator_;
		normalize();
		return *this;
	}

	// постфикс --
	Fraction operator--(int)
	{
		Fraction temp = *this;
		--(*this);
		return temp;
	}
};

int main()
{
	setlocale(LC_ALL, "Russian");

	int n1, d1, n2, d2;

	std::cout << "Введите числитель дроби 1: ";
	std::cin >> n1;
	std::cout << "Введите знаменатель дроби 1: ";
	std::cin >> d1;

	std::cout << "Введите числитель дроби 2: ";
	std::cin >> n2;
	std::cout << "Введите знаменатель дроби 2: ";
	std::cin >> d2;

	Fraction f1(n1, d1);
	Fraction f2(n2, d2);

	// операции
	f1.print(); std::cout << " + "; f2.print(); std::cout << " = ";
	(f1 + f2).print(); std::cout << "\n";

	f1.print(); std::cout << " - "; f2.print(); std::cout << " = ";
	(f1 - f2).print(); std::cout << "\n";

	f1.print(); std::cout << " * "; f2.print(); std::cout << " = ";
	(f1 * f2).print(); std::cout << "\n";

	f1.print(); std::cout << " / "; f2.print(); std::cout << " = ";
	(f1 / f2).print(); std::cout << "\n";

	// демонстрация ++
	std::cout << "++";
	f1.print(); std::cout << " * ";
	f2.print(); std::cout << " = ";
	(++f1 * f2).print(); std::cout << "\n";

	std::cout << "Значение дроби 1 = ";
	f1.print(); std::cout << "\n";

	// демонстрация --
	f1.print(); std::cout << "-- * ";
	f2.print(); std::cout << " = ";
	(f1-- * f2).print(); std::cout << "\n";

	std::cout << "Значение дроби 1 = ";
	f1.print(); std::cout << "\n";

	return 0;
}
/*
 * Sam Reiter <sreiter@scu.edu>
 */
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include "person.h"

using namespace std;
using namespace csen79;

inline double BMI(const double weight, const double height) {
	return (weight / (height * height)) * 703.0;
}

// Function pointer for height comparison
bool heightCompare(const Person& p, double height) {
	return p.getHeight() >= height;
}

int main(int argc, char *argv[]) {
    std::vector<Person> plist;
    Person p;
	constexpr double targetHeight = 70.0;
	constexpr double targetWeight = 150.0;
	const double targetBMI = BMI(targetWeight, targetHeight);
	constexpr Person::Gender targetGender = Person::Female;
	const std::pair<double, string> BMICategory[] = {{18.85, "Underweight"},
	                                         {24.99, "Normal weight"},
											 {29.99, "Overweight"},
											 {1000.0, "Obesity"}};

    while (std::cin >> p)
        plist.push_back(p);


	/*
	 * Students to do:
	 * 1. Compute percentage of people within each BMI range. (DONE)
	 * 2. Sort the records by gender then by last name. (DONE)
	 * 3. Find the first person at or more than the target height (DONE)
	 * 4. Find the person at or just more than the target weight and of the target gender (DONE)
	 * 5. Find the first person at or more than the target BMI. (DONE)
	 *
	 * For 1, use "std::map" to collect the count. YES
	 * For 2 to 5, make use of the C++ "iterator" feature. YES
	 *
	 * For the above, must use each of the below at least once.
	 * Function pointer, lambda function, and functor (DONE)
	 */

	// 1. Count BMI ranges and compute percentages using std::map
	//uses iterator and map
	std::map<string, int> bmiCounts;
	
	// Initialize the map with BMI categories
	for (const auto& category : BMICategory) {
		bmiCounts[category.second] = 0;
	}
	
	// Count people in each BMI range using iterator
	for (auto it = plist.begin(); it != plist.end(); ++it) {
		double personBMI = BMI(it->getWeight(), it->getHeight());
		
		// Find the appropriate BMI category using BMICategory thresholds
		if (personBMI < BMICategory[0].first) {
			bmiCounts["Underweight"]++;
		} else if (personBMI <= BMICategory[1].first) {
			bmiCounts["Normal weight"]++;
		} else if (personBMI <= BMICategory[2].first) {
			bmiCounts["Overweight"]++;
		} else {
			bmiCounts["Obesity"]++;
		}
	}
	
	// Calculate and output percentages
	int totalPeople = plist.size();
	cout << "\n=== BMI Distribution ===" << endl;
	cout << fixed << setprecision(2);
	for (const auto& category : BMICategory) {
		double percentage = (totalPeople > 0) ? (bmiCounts[category.second] * 100.0 / totalPeople) : 0.0;
		cout << category.second << ": " << percentage << "%" << endl;
	}
	
	// 2. Sort by gender then by last name using comparator
	//uses lambda function
	std::sort(plist.begin(), plist.end(), [](const Person& a, const Person& b) {
		if (a.getGender() != b.getGender()) {
			return a.getGender() < b.getGender();
		}
		return a.getLName() < b.getLName();
	});
	
	// Output sorted vector using iterator
	cout << "\n=== Sorted by Gender then Last Name ===" << endl;
	for (auto it = plist.begin(); it != plist.end(); ++it) {
		cout << *it << endl;
	}
	
	// 3. Find first person >= targetHeight using FUNCTION POINTER and iterator
	bool (*heightComparePtr)(const Person&, double) = heightCompare;
	auto heightIt = plist.begin();
	while (heightIt != plist.end()) {
		if (heightComparePtr(*heightIt, targetHeight)) {
			break;
		}
		++heightIt;
	}
	
	cout << "\n=== First person at or taller than " << targetHeight << " ===" << endl;
	if (heightIt != plist.end()) {
		cout << *heightIt << endl;
	} else {
		cout << "Not found" << endl;
	}
	
	// 4. Find first person >= targetWeight AND targetGender using FUNCTOR and iterator
	class WeightGenderFinder {
	private:
		double weight;
		Person::Gender gender;
	public:
		WeightGenderFinder(double w, Person::Gender g) : weight(w), gender(g) {}
		// Functor to check if a person meets the weight and gender criteria
		bool operator()(const Person& p) const {
			return p.getWeight() >= weight && p.getGender() == gender;
		}
	};
	
	WeightGenderFinder finder(targetWeight, targetGender);
	auto weightGenderIt = plist.begin();
	while (weightGenderIt != plist.end()) {
		if (finder(*weightGenderIt)) {
			break;
		}
		++weightGenderIt;
	}
	
	cout << "\n=== First person at or heavier than " << targetWeight 
	     << " and gender " << (char)targetGender << " ===" << endl;
	if (weightGenderIt != plist.end()) {
		cout << *weightGenderIt << endl;
	} else {
		cout << "Not found" << endl;
	}
	
	// 5. Find first person >= targetBMI using LAMBDA and iterator
	auto bmiIt = plist.begin();
	while (bmiIt != plist.end()) {
		if ([targetBMI](const Person& p) {
			return BMI(p.getWeight(), p.getHeight()) >= targetBMI;
		}(*bmiIt)) {
			break;
		}
		++bmiIt;
	}
	
	cout << "\n=== First person at or more than BMI " << fixed << setprecision(2) << targetBMI << " ===" << endl;
	if (bmiIt != plist.end()) {
		cout << *bmiIt << " (BMI: " << fixed << setprecision(2) << BMI(bmiIt->getWeight(), bmiIt->getHeight()) << ")" << endl;
	} else {
		cout << "Not found" << endl;
	}

	return EXIT_SUCCESS;
}

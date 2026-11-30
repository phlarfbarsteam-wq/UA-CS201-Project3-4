#pragma once
#include <string>

class Patient {
    std::string name;
    int age;
    std::string dob;
    int condition;
    int arrivalTick;
    int deadline;

public:
    /*
     * Create a patient.
     * Input:  name, age, date of birth ("YYYY-MM-DD"), condition, the tick
     *         the patient arrives, and the deadline (ticks they can wait
     *         before becoming critical).
     * Output: a Patient. Condition is clamped to 0-10.
     */
    Patient(std::string name, int age, std::string dob, int condition,
            int arrivalTick, int deadline);

    // Returns the patient's name.
    std::string getName() const;

    // Returns the patient's age.
    int getAge() const;

    // Returns the date of birth, "YYYY-MM-DD".
    std::string getDob() const;

    // Returns the condition, 0 (healthy) to 10 (critical).
    int getCondition() const;

    // Returns the tick the patient arrives.
    int getArrivalTick() const;

    // Returns the ticks left before the patient becomes critical.
    int getDeadline() const;

    /*
     * Advance this patient's deadline by one tick.
     * Output: true if the condition changed (the deadline ran out and the
     *         patient became critical). false if it did not change or the
     *         patient was already critical.
     */
    bool escalate();

    // Treatment finished: set the condition to 0 (healthy).
    void heal();
};

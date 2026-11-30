#pragma once
#include <memory>
#include <string>
#include <vector>

#include "BTree.hpp"
#include "Doctor.hpp"
#include "Patient.hpp"

// Heap ordering: true if a is less urgent than b (lower condition, then later arrival).
struct PatientOrder {
    bool operator()(const std::shared_ptr<Patient>& a,
                    const std::shared_ptr<Patient>& b) const;
};

class Simulation {
    int tick;
    BTree<std::shared_ptr<Patient>> patients;
    BTree<std::shared_ptr<Doctor>> doctors;
    std::vector<std::shared_ptr<Doctor>> doctorList;
    std::vector<std::shared_ptr<Patient>> pending;
    std::vector<std::shared_ptr<Patient>> waiting;
public:
    // Create an empty simulation at tick 0 with both B-Trees at t = 3.
    Simulation();

    /*
     * Load the datasets and build the indexes.
     * Input:  paths to the patient and doctor CSV files (each has a header
     *         row; fields are comma separated).
     * Output: patients are stored in pending and the patient B-Tree; doctors
     *         are stored in doctorList and the doctor B-Tree.
     */
    void loadData(std::string patientCsv, std::string doctorCsv);

    /*
     * Advance the simulation one tick (one hour). In order: doctors finish
     * and heal patients, waiting patients escalate, arrivals join the queue,
     * the heap is rebuilt if anything changed, free doctors take the most
     * urgent patients, then the tick increments.
     */
    void nextTick();

    /*
     * Look up a patient by date of birth.
     * Input:  dob, "YYYY-MM-DD".
     * Output: the patient, or nullptr if no patient has that DOB.
     */
    std::shared_ptr<Patient> findPatient(std::string dob);

    /*
     * Look up a doctor by date of birth.
     * Input:  dob, "YYYY-MM-DD".
     * Output: the doctor, or nullptr if no doctor has that DOB.
     */
    std::shared_ptr<Doctor> findDoctor(std::string dob);

    // Returns a copy of the waiting queue, most urgent first.
    std::vector<std::shared_ptr<Patient>> getWaiting();

    // Returns the full doctor roster, on or off shift.
    std::vector<std::shared_ptr<Doctor>> getDoctors();

    // Returns the current tick.
    int getTick() const;
};

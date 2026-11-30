#pragma once
#include <deque>
#include <memory>
#include <string>
#include <unordered_map>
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
    BTree<std::vector<std::shared_ptr<Patient>>> patients;
    BTree<std::vector<std::shared_ptr<Doctor>>> doctors;
    std::unordered_map<std::string, std::vector<Patient*>> patientsByName;
    std::vector<std::shared_ptr<Doctor>> doctorList;
    std::deque<std::shared_ptr<Patient>> pending;
    std::vector<std::shared_ptr<Patient>> waiting;

    // Keep only on-shift doctors in the doctor B-Tree; doctorList is unchanged.
    void refreshDoctorIndex();

    // Remove one discharged patient from the name index; drop the name's
    // entry when its last patient is gone.
    void removePatientFromNameIndex(const Patient* patient);

public:
    // Create an empty simulation at tick 0 with both B-Trees at t = 3.
    Simulation();

    /*
     * Load the datasets and build the indexes.
     * Input:  paths to the patient and doctor CSV files (each has a header
     *         row; fields are comma separated).
     * Output: patients are stored in pending, sorted by arrival tick; doctors
     *         are stored in doctorList and the doctor tree.
     */
    void loadData(std::string patientCsv, std::string doctorCsv);

    /*
     * Advance the simulation one tick (one hour). In order: doctors finish
     * and discharge patients, waiting patients escalate, arrivals join the
     * queue and the indexes, the heap is rebuilt if anything changed, free doctors take the
     * most urgent patients, then the tick increments and the doctor index
     * is refreshed.
     */
    void nextTick();

    /*
     * Look up patients by date of birth.
     * Input:  dob, "YYYY-MM-DD".
     * Output: every patient with that DOB in the tree, or an empty vector
     *         (patients are indexed on arrival and removed at discharge).
     */
    std::vector<std::shared_ptr<Patient>> findPatients(std::string dob);

    // Exact-name matches; returned pointers remain owned by this simulation.
    std::vector<Patient*> findPatientsByName(const std::string& name) const;

    /*
     * Look up doctors by date of birth.
     * Input:  dob, "YYYY-MM-DD".
     * Output: every indexed doctor with that DOB, or an empty vector. Only
     *         doctors on shift at the current tick are indexed.
     */
    std::vector<std::shared_ptr<Doctor>> findDoctors(std::string dob);

    // Returns a copy of the waiting queue, most urgent first.
    std::vector<std::shared_ptr<Patient>> getWaiting();

    // Returns the full doctor roster, on or off shift.
    std::vector<std::shared_ptr<Doctor>> getDoctors();

    // Snapshot the DOB tree as levels containing nodes containing their keys.
    std::vector<std::vector<std::vector<std::string>>> getPatientTreeLevels() const;

    // Returns the current tick.
    int getTick() const;
};

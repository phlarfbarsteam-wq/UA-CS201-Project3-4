#pragma once
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "BTree.hpp"
#include "Doctor.hpp"
#include "Patient.hpp"



#include <deque>
#include <tuple>
#include <cstddef>
#include "LLRB.hpp"

class Simulation {
    int tick;
    BTree<std::vector<std::shared_ptr<Patient>>> patients;
    BTree<std::vector<std::shared_ptr<Doctor>>> doctors;
    std::unordered_map<std::string, std::vector<Patient*>> patientsByName;
    std::vector<std::shared_ptr<Doctor>> doctorList;
    std::deque<std::shared_ptr<Patient>> pending;
    // Smaller keys have higher priority (severity arrival fifo)
    using PriorityKey = std::tuple<int, int, std::size_t>;
    using PatientPtr = std::shared_ptr<Patient>;
    LLRB<PriorityKey, PatientPtr> waiting;
    std::size_t nextPatientId = 0;

    void refreshDoctorIndex();
    void removePatientFromNameIndex(const Patient* patient);

public:
    Simulation();

    void loadData(std::string patientCsv, std::string doctorCsv);
    void nextTick();

    std::vector<std::shared_ptr<Patient>> findPatients(std::string dob);
    // Exact-name matches; returned pointers remain owned by this simulation.
    std::vector<Patient*> findPatientsByName(const std::string& name) const;
    std::vector<std::shared_ptr<Doctor>> findDoctors(std::string dob);

    std::vector<std::shared_ptr<Patient>> getWaiting();
    std::vector<std::shared_ptr<Doctor>> getDoctors();
    // Snapshot the DOB tree as levels containing nodes containing their keys.
    std::vector<std::vector<std::vector<std::string>>> getPatientTreeLevels() const;
    int getTick() const;
};

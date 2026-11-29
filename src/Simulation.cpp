#include "Simulation.hpp"
#include <fstream>
#include <algorithm>
#include <sstream>
#include <string>


// inserts person at DOB (previously overwritten)
template <typename T>
static void indexInsert(BTree<std::vector<std::shared_ptr<T>>>& tree,const std::shared_ptr<T>& person) {
    auto* bucket = tree.search(person->getDob());

    if (!bucket)
    {
        tree.insert(person->getDob(), {person});
    } else 
    if (std::find(bucket->begin(), bucket->end(), person)== bucket->end())
    {
        bucket->push_back(person);

    }
}


// remove a person + delete key when empty
template <typename T>
static void indexErase(BTree<std::vector<std::shared_ptr<T>>>& tree,const std::shared_ptr<T>& person) 
{
    auto* bucket = tree.search(person->getDob());

    if (!bucket)
        {return;}

    bucket->erase( std::remove(bucket->begin(), bucket->end(), person),bucket->end() );

    if (bucket->empty())
    {
        tree.erase(person->getDob());
    }
}



Simulation::Simulation() : tick(0), patients(3), doctors(3) {}

void Simulation::loadData(std::string patientCsv, std::string doctorCsv) {
    std::ifstream p_in(patientCsv);
    std::string line;
    std::getline(p_in, line); // skip header
    while (std::getline(p_in, line)) {
        std::stringstream ss(line);
        std::vector<std::string> f;
        std::string field;
        while (std::getline(ss, field, ',')) f.push_back(field);
        auto patient = std::make_shared<Patient>(
            f[0], std::stoi(f[1]), f[2], std::stoi(f[3]), std::stoi(f[4]), std::stoi(f[5]));
        pending.push_back(patient);
    }

    std::stable_sort(pending.begin(), pending.end(), 
        [](const auto& a, const auto& b) 
        { 
            return a->getArrivalTick() < b->getArrivalTick(); 
        }
    );

    std::ifstream d_in(doctorCsv);
    std::getline(d_in, line); // skip header
    while (std::getline(d_in, line)) {
        std::stringstream ss(line);
        std::vector<std::string> f;
        std::string field;
        while (std::getline(ss, field, ',')) f.push_back(field);
        doctorList.push_back(std::make_shared<Doctor>(
            f[0], std::stoi(f[1]), f[2], std::stoi(f[3]), std::stoi(f[4]), std::stoi(f[5])));
    }

    refreshDoctorIndex();
}

void Simulation::nextTick() {
    for (const auto& d : doctorList) {
        if (d->isTreatmentDone(tick)) {
            auto finishedPatient = d->finish();
            finishedPatient->heal();
            // Discharged patients should no longer be returned by DOB lookup.
            indexErase(patients, finishedPatient);
            removePatientFromNameIndex(finishedPatient.get());
        }
    }

    // Collect changed priorities first; modifying the tree during traversal
    // would invalidate its structure. Deadlines still advance once per tick.
    std::vector<std::pair<PriorityKey, PatientPtr>> escalated;
    waiting.forEach( [&](const PriorityKey& key, const PatientPtr& p) 
        {
            if (p->escalate())
            {
                escalated.emplace_back(key, p);
            }
        }
    );

    for (const auto& entry : escalated) 
    {
        waiting.erase(entry.first);
        auto key = entry.first;
        std::get<0>(key) = -entry.second->getCondition();
        waiting.insert(key, entry.second);
    }

    while (!pending.empty() && pending.front()->getArrivalTick() <= tick)
    {
        auto p = pending.front();
        pending.pop_front();

        indexInsert(patients, p);
        patientsByName[p->getName()].push_back(p.get());
        waiting.insert({-p->getCondition(), p->getArrivalTick(), nextPatientId++}, p);
    }

    for (const auto& d : doctorList) {
        if (waiting.empty()) break;
        if (d->isFree(tick)) {
            d->treat(waiting.popMin(), tick);
        }
    }

    ++tick;
    // Keep doctor lookups aligned with the tick shown to the user.
    refreshDoctorIndex();
}

void Simulation::refreshDoctorIndex() {
    for (const auto& d : doctorList) {
        if (d->isOnShift(tick)) {
            indexInsert(doctors, d);
        } else {
            // The roster remains intact; only off-shift doctors leave the index.
            indexErase(doctors, d);
        }
    }
}

void Simulation::removePatientFromNameIndex(const Patient* patient) {
    // Drop the entry when its last same-name patient is discharged.
    auto entry = patientsByName.find(patient->getName());
    if (entry == patientsByName.end()) {
        return;
    }

    auto& matches = entry->second;
    matches.erase(std::remove(matches.begin(), matches.end(), patient),
                  matches.end());
    if (matches.empty()) {
        patientsByName.erase(entry);
    }
}

std::vector<std::shared_ptr<Patient>> Simulation::findPatients(std::string dob) 
{
    auto* p = patients.search(dob); // pointer to stored shared_ptr (of patient)
    return p ? *p : std::vector<std::shared_ptr<Patient>>{};
}


std::vector<Patient*> Simulation::findPatientsByName(
    const std::string& name) const {
    // Return every active exact-name match in one hash lookup.
    const auto entry = patientsByName.find(name);
    return entry == patientsByName.end() ? std::vector<Patient*>{}
                                         : entry->second;
}


std::vector<std::shared_ptr<Doctor>> Simulation::findDoctors(std::string dob) 
{
    auto* d = doctors.search(dob);
    return d ? *d : std::vector<std::shared_ptr<Doctor>>{};
}

std::vector<std::shared_ptr<Patient>> Simulation::getWaiting() {
    std::vector<PatientPtr> out;
    // innorder traversal gives patients by priority without sorting
    waiting.forEach( [&](const PriorityKey&, const PatientPtr& p) 
        {
            out.push_back(p);
        }
    );
    return out;
}

std::vector<std::shared_ptr<Doctor>> Simulation::getDoctors() {
    return doctorList;
}

std::vector<std::vector<std::vector<std::string>>>
Simulation::getPatientTreeLevels() const {
    return patients.levelKeys();
}

int Simulation::getTick() const {
    return tick;
}

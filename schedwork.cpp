#ifndef RECCHECK
#include <set>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
// add or remove necessary headers as you please

#endif

#include "schedwork.h"

using namespace std;

// a constant that can be used to indicate an INVALID 
// worker ID if that is useful to your implementation.
// Feel free to not use or delete.
static const Worker_T INVALID_ID = (unsigned int)-1;


// Add prototypes for any helper functions here
bool isValid(size_t day, size_t shift, const AvailabilityMatrix& avail, const DailySchedule& sched, const vector<size_t>& workCnt, size_t maxShifts);
bool scheduleHelper(size_t day, size_t shift, const AvailabilityMatrix& avail, const size_t dailyNeed, const size_t maxShifts, DailySchedule& sched, vector<size_t>& workCnt);

// Add your implementation of schedule() and other helper functions here
bool isValid(size_t day, size_t shift, const AvailabilityMatrix& avail, const DailySchedule& sched, const vector<size_t>& workCnt, size_t maxShifts)
{
    Worker_T worker = sched[day][shift];
    // check availability
    if(!avail[day][worker]){
        return false;
    }
    // check max shifts
    if(workCnt[worker] > maxShifts){
        return false;
    }
    return true;
}

bool scheduleHelper(size_t day, size_t shift, const AvailabilityMatrix& avail, const size_t dailyNeed, const size_t maxShifts, DailySchedule& sched, vector<size_t>& workCnt)
{
    // base case
    if(day == avail.size()){ // all days and shifts are assigned successfully
        return true;
    }
    if(shift == dailyNeed){ // finished assigning all shifts for the current day, move to the next day
        return scheduleHelper(day + 1, 0, avail, dailyNeed, maxShifts, sched, workCnt);
    }

    for(Worker_T worker = 0; worker < avail[0].size(); worker++){ // loop through all workers 
        sched[day][shift] = worker;
        workCnt[worker]++;
        if(isValid(day, shift, avail, sched, workCnt, maxShifts)){
            if(scheduleHelper(day, shift + 1, avail, dailyNeed, maxShifts, sched, workCnt)){
                return true;
            }
        }
        // backtrack, reset the work count
        workCnt[worker]--;
    }
    return false;
}

bool schedule(
    const AvailabilityMatrix& avail, // avail[day][worker]
    const size_t dailyNeed,
    const size_t maxShifts,
    DailySchedule& sched // sched[day][shift] = worker id
)
{
    if(avail.size() == 0U){
        return false;
    }
    sched.clear();
    // Add your code below
    size_t numWorkers = avail[0].size(); // total number of workers

    vector<size_t> workCnt(numWorkers, 0); // a vector storing the number of shifts assigned to each worker

    // initialize sched with INVALID_ID
    size_t numDays = avail.size();
    sched.resize(numDays, vector<Worker_T>(dailyNeed));

    return scheduleHelper(0, 0, avail, dailyNeed, maxShifts, sched, workCnt);
}


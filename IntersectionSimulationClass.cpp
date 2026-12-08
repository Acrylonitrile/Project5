#include <iostream>
#include <string>
#include <fstream>
using namespace std;

#include "IntersectionSimulationClass.h"
#include "EventClass.h"
#include "random.h"
#include "FIFOQueueClass.h"
#include "convertToLower.h"

// Programmer: Anhad Bhati
// Date: December 7, 2026
// Purpose: A class that will act as the basis for an event-driven
//          simulation involving traffic flow through an intersection
//          that is managed via a traffic light.

void IntersectionSimulationClass::readParametersFromFile(
     const string &paramFname
     )
{
  bool success = true;;
  ifstream paramF;

  paramF.open(paramFname.c_str());

  //Check that the file was able to be opened...
  if (paramF.fail())
  {
    success = false;
    cout << "ERROR: Unable to open parameter file: " << paramFname << endl;
  }
  else
  {
    //Now read in all the params, according to the specified format of
    //the text-based parameter file.
    if (success)
    {
      paramF >> randomSeedVal;
      if (paramF.fail() ||
          randomSeedVal < 0)
      {
        success = false;
        cout << "ERROR: Unable to read/set random generator seed" << endl;
      }
    }

    if (success)
    {
      paramF >> timeToStopSim;
      if (paramF.fail() ||
          timeToStopSim <= 0)
      {
        success = false;
        cout << "ERROR: Unable to read/set simulation end time" << endl;
      }
    }

    if (success)
    {
      paramF >> eastWestGreenTime >> eastWestYellowTime;
      if (paramF.fail() ||
          eastWestGreenTime <= 0 ||
          eastWestYellowTime <= 0)
      {
        success = false;
        cout << "ERROR: Unable to read/set east-west times" << endl;
      }
    }

    if (success)
    {
      paramF >> northSouthGreenTime >> northSouthYellowTime;
      if (paramF.fail() ||
          northSouthGreenTime <= 0 ||
          northSouthYellowTime <= 0)
      {
        success = false;
        cout << "ERROR: Unable to read/set north-south times" << endl;
      }
    }

    if (success)
    {
      paramF >> eastArrivalMean >> eastArrivalStdDev;
      if (paramF.fail() ||
          eastArrivalMean <= 0 ||
          eastArrivalStdDev < 0)
      {
        success = false;
        cout << "ERROR: Unable to read/set east arrival distribution" << endl;
      }
    }

    if (success)
    {
      paramF >> westArrivalMean >> westArrivalStdDev;
      if (paramF.fail() ||
          westArrivalMean <= 0 ||
          westArrivalStdDev < 0)
      {
        success = false;
        cout << "ERROR: Unable to read/set west arrival distribution" << endl;
      }
    }

    if (success)
    {
      paramF >> northArrivalMean >> northArrivalStdDev;
      if (paramF.fail() ||
          northArrivalMean <= 0 ||
          northArrivalStdDev < 0)
      {
        success = false;
        cout << "ERROR: Unable to read/set north arrival distribution" << endl;
      }
    }

    if (success)
    {
      paramF >> southArrivalMean >> southArrivalStdDev;
      if (paramF.fail() ||
          southArrivalMean <= 0 ||
          southArrivalStdDev < 0)
      {
        success = false;
        cout << "ERROR: Unable to read/set south arrival distribution" << endl;
      }
    }

    if (success)
    {
      paramF >> percentCarsAdvanceOnYellow;
      if (paramF.fail() || 
          percentCarsAdvanceOnYellow < 0 ||
          percentCarsAdvanceOnYellow > 100)
      {
        success = false;
        cout << "ERROR: Unable to read/set percentage yellow advance" << endl;
      }

      //Use the specified seed to seed the random number generator
      setSeed(randomSeedVal);
    }

    paramF.close();
  }

  //Let the caller know whether things went well or not by printing the
  if (!success)
  {
    cout << "ERROR: Parameter file was NOT read in successfully, so the " <<
            "simulation is NOT setup properly!" << endl;
    isSetupProperly = false;
  }
  else
  {
    cout << "Parameters read in successfully - simulation is ready!" << endl;
    isSetupProperly = true;
  }
}

void IntersectionSimulationClass::printParameters() const
{
  cout << "===== Begin Simulation Parameters =====" << endl;
  if (!isSetupProperly)
  {
    cout << "  Simulation is not yet properly setup!" << endl;
  }
  else
  {
    cout << "  Random generator seed: " << randomSeedVal << endl;
    cout << "  Simulation end time: " << timeToStopSim << endl;

    cout << "  East-West Timing -" <<
            " Green: " << eastWestGreenTime << 
            " Yellow: " << eastWestYellowTime <<
            " Red: " << getEastWestRedTime() << endl;

    cout << "  North-South Timing -" <<
            " Green: " << northSouthGreenTime << 
            " Yellow: " << northSouthYellowTime <<
            " Red: " << getNorthSouthRedTime() << endl;

    cout << "  Arrival Distributions:" << endl;
    cout << "    East - Mean: " << eastArrivalMean << 
            " StdDev: " << eastArrivalStdDev << endl;
    cout << "    West - Mean: " << westArrivalMean << 
            " StdDev: " << westArrivalStdDev << endl;
    cout << "    North - Mean: " << northArrivalMean << 
            " StdDev: " << northArrivalStdDev << endl;
    cout << "    South - Mean: " << southArrivalMean << 
            " StdDev: " << southArrivalStdDev << endl;

    cout << "  Percentage cars advancing through yellow: " <<
            percentCarsAdvanceOnYellow << endl;
  }
  cout << "===== End Simulation Parameters =====" << endl;
}

void IntersectionSimulationClass::scheduleArrival(
     const string &travelDir
     )
{
  double meanValue, stdDevValue;
  int typeId;
  getArrivalParameters(travelDir, meanValue, stdDevValue, typeId);


  int timeOccurs = currentTime + getPositiveNormal(meanValue, stdDevValue);

  EventClass arrivalEvent(timeOccurs, typeId);
  eventList.insertValue(arrivalEvent);
  std::cout << "Time: " << currentTime << " "
            << "Scheduled " << arrivalEvent << endl;
}

void IntersectionSimulationClass::scheduleLightChange(
     )
{
  int nextLightTypeId = EVENT_UNKNOWN, timeOccurs;
  getNextLightParameters(nextLightTypeId, timeOccurs);
  
  EventClass lightChangeEvent(timeOccurs, nextLightTypeId);
  eventList.insertValue(lightChangeEvent);
  std::cout << "Time: " << currentTime << " "
            << "Scheduled " << lightChangeEvent << endl;
}

bool IntersectionSimulationClass::handleNextEvent(
     )
{
  EventClass currentEvent;
  bool hasEvent = eventList.removeFront(currentEvent);
  // Check for empty event queue
  if(!hasEvent)
  {
    return false;
  }
  // Check if event time is out of range
  else if(currentEvent.getTimeOccurs() > timeToStopSim)
  {
    std::cout << endl << "Next event occurs AFTER the simulation end time (" 
              << currentEvent << ")!" << endl;
    return false;
  }
  else
  {
    std::cout << endl << "Handling " << currentEvent << endl;
    currentTime = currentEvent.getTimeOccurs();
    int eventTypeId = currentEvent.getType();

    // Handling arrival events
    if(eventTypeId == EVENT_ARRIVE_EAST ||
       eventTypeId == EVENT_ARRIVE_NORTH || 
       eventTypeId == EVENT_ARRIVE_SOUTH ||
       eventTypeId == EVENT_ARRIVE_WEST)
    {
      string travelDir;
      int* maxQueueLength = 0;
      FIFOQueueClass<CarClass>* carQueuePtr = 0;

      // Get the objects which need to be modified
      getArrivalQueueValues(eventTypeId, travelDir,carQueuePtr,maxQueueLength);

      CarClass newCar(travelDir, currentTime);
      carQueuePtr->enqueue(newCar);

      // Check and update max queue length
      if(*maxQueueLength < carQueuePtr->getNumElems())
      {
        *maxQueueLength = carQueuePtr->getNumElems();
      }

      std::cout << "Time: " << currentTime << " "
                << newCar << " - new queue length: "
                << carQueuePtr->getNumElems() << endl;

      scheduleArrival(travelDir);
    }
    // Light change events
    else if(eventTypeId == EVENT_CHANGE_GREEN_EW ||
            eventTypeId == EVENT_CHANGE_GREEN_NS ||
            eventTypeId == EVENT_CHANGE_YELLOW_EW ||
            eventTypeId == EVENT_CHANGE_YELLOW_NS)
    {
      FIFOQueueClass<CarClass>* carQueuePtr = 0;
      FIFOQueueClass<CarClass>* oppositeCarQueuePtr = 0;
      std::string travelDir, oppositeTravelDir;
      std::string lightColor;
      int maxCarsTravelling = 0;

      // Get the objects to be modified according to direction
      getLightChangeParameters(eventTypeId, carQueuePtr,
                               oppositeCarQueuePtr,
                               travelDir, oppositeTravelDir,
                               lightColor, maxCarsTravelling);

      std::cout << "Advancing cars on " 
                << convertToLower(travelDir) << "-" 
                << convertToLower(oppositeTravelDir) 
                << " " << lightColor << "!" << endl;
      
      // Print current lengths before advancement
      printQueueLengthBeforeAdvance(travelDir, carQueuePtr->getNumElems());
      printQueueLengthBeforeAdvance(oppositeTravelDir, 
                                    oppositeCarQueuePtr->getNumElems());

      // Advance cars in direction and get number of cars travelled
      int numCarsTravelled = advanceCarsInDirection(
                                *carQueuePtr, travelDir, 
                                lightColor, maxCarsTravelling
                              );

      // Advance cars in opposite direction and get number of cars travelled
      int numCarsTravelledOpposite = advanceCarsInDirection(
                                        *oppositeCarQueuePtr, oppositeTravelDir,
                                        lightColor, maxCarsTravelling
                                      );

      // Print out a message if queue is empty on yellow light
      if(lightColor == YELLOW_COLOR && carQueuePtr->getNumElems() == 0)
      {
        printOnEmptyYellow(travelDir);
      }
      if(lightColor == YELLOW_COLOR && oppositeCarQueuePtr->getNumElems() == 0)
      {
        printOnEmptyYellow(oppositeTravelDir);
      }

      // Print cars travelled in each direction at the end
      printCarsTravelledAfterEvent(travelDir, 
                                   numCarsTravelled, 
                                   lightColor, 
                                   carQueuePtr->getNumElems());    
      printCarsTravelledAfterEvent(oppositeTravelDir, 
                                   numCarsTravelledOpposite, 
                                   lightColor, 
                                   oppositeCarQueuePtr->getNumElems());

      // Change current light and schedule next light change
      setNewLight(eventTypeId);
      scheduleLightChange();
    }
  return true;
  }
}

void IntersectionSimulationClass::printStatistics(
     ) const
{
  cout << "===== Begin Simulation Statistics =====" << endl;
  cout << "  Longest east-bound queue: " << maxEastQueueLength << endl;
  cout << "  Longest west-bound queue: " << maxWestQueueLength << endl;
  cout << "  Longest north-bound queue: " << maxNorthQueueLength << endl;
  cout << "  Longest south-bound queue: " << maxSouthQueueLength << endl;
  cout << "  Total cars advanced east-bound: " <<
          numTotalAdvancedEast << endl;
  cout << "  Total cars advanced west-bound: " <<
          numTotalAdvancedWest << endl;
  cout << "  Total cars advanced north-bound: " <<
          numTotalAdvancedNorth << endl;
  cout << "  Total cars advanced south-bound: " <<
          numTotalAdvancedSouth << endl;
  cout << "===== End Simulation Statistics =====" << endl;
}

void IntersectionSimulationClass::getArrivalParameters(const string &travelDir, 
                                                       double &meanValue, 
                                                       double &stdDevValue,
                                                       int& typeId) const
{
  if(travelDir == EAST_DIRECTION)
  {
    meanValue = eastArrivalMean;
    stdDevValue = eastArrivalStdDev;
    typeId = EVENT_ARRIVE_EAST;
  }
  else if(travelDir == WEST_DIRECTION)
  {
    meanValue = westArrivalMean;
    stdDevValue = westArrivalStdDev;
    typeId = EVENT_ARRIVE_WEST;
  }
  else if(travelDir == NORTH_DIRECTION)
  {
    meanValue = northArrivalMean;
    stdDevValue = northArrivalStdDev;
    typeId = EVENT_ARRIVE_NORTH;
  }
  else
  {
    meanValue = southArrivalMean;
    stdDevValue = southArrivalStdDev;
    typeId = EVENT_ARRIVE_SOUTH;
  }
}

void IntersectionSimulationClass::getNextLightParameters(int &nextLightTypeId,
                                                         int &timeOccurs) const
{
  if(currentLight == LIGHT_GREEN_EW)
  {
    nextLightTypeId = EVENT_CHANGE_YELLOW_EW;
    timeOccurs = currentTime + eastWestGreenTime;
  }
  else if(currentLight == LIGHT_YELLOW_EW)
  {
    nextLightTypeId = EVENT_CHANGE_GREEN_NS;
    timeOccurs = currentTime + eastWestYellowTime;
  }
  else if(currentLight == LIGHT_GREEN_NS)
  {
    nextLightTypeId = EVENT_CHANGE_YELLOW_NS;
    timeOccurs = currentTime + northSouthGreenTime;
  }
  else if(currentLight == LIGHT_YELLOW_NS)
  {
    nextLightTypeId = EVENT_CHANGE_GREEN_EW;
    timeOccurs = currentTime + northSouthYellowTime;
  }
}

void IntersectionSimulationClass::getArrivalQueueValues(
                                            const int& typeId,
                                            string& travelDir,
                                            FIFOQueueClass<CarClass>*& carQueue,
                                            int*& maxQueueLength
                                          ) 
{
  if(typeId == EVENT_ARRIVE_EAST)
  {
    travelDir = EAST_DIRECTION;
    carQueue = &eastQueue;
    maxQueueLength = &maxEastQueueLength;
  }
  else if(typeId == EVENT_ARRIVE_WEST)
  {
    travelDir = WEST_DIRECTION;
    carQueue = &westQueue;
    maxQueueLength = &maxWestQueueLength;
  }
  else if(typeId == EVENT_ARRIVE_NORTH)
  {
    travelDir = NORTH_DIRECTION;
    carQueue = &northQueue;
    maxQueueLength = &maxNorthQueueLength;
  }
  else
  {
    travelDir = SOUTH_DIRECTION;
    carQueue = &southQueue;
    maxQueueLength = &maxSouthQueueLength;
  }
}

void IntersectionSimulationClass::getLightChangeParameters(const int& typeId, 
                                   FIFOQueueClass<CarClass>*& carQueue,
                                   FIFOQueueClass<CarClass>*& oppositeCarQueue,
                                   string& travelDir,
                                   string& oppositeTravelDir,
                                   string& lightColor,
                                   int& maxCarsTravelling)
{
  if(typeId == EVENT_CHANGE_GREEN_EW)
  {
    carQueue = &northQueue;
    oppositeCarQueue = &southQueue;
    travelDir = NORTH_DIRECTION;
    oppositeTravelDir = SOUTH_DIRECTION;
    lightColor = YELLOW_COLOR;
    maxCarsTravelling = northSouthYellowTime;
  }
  else if(typeId == EVENT_CHANGE_GREEN_NS)
  {
    carQueue = &eastQueue;
    oppositeCarQueue = &westQueue;
    travelDir = EAST_DIRECTION;
    oppositeTravelDir = WEST_DIRECTION;
    lightColor = YELLOW_COLOR;
    maxCarsTravelling = eastWestYellowTime;
  }
  else if(typeId == EVENT_CHANGE_YELLOW_EW)
  {
    carQueue = &eastQueue;
    oppositeCarQueue = &westQueue;
    travelDir = EAST_DIRECTION;
    oppositeTravelDir = WEST_DIRECTION;
    lightColor = GREEN_COLOR;
    maxCarsTravelling = eastWestGreenTime;
  }
  else
  {
    carQueue = &northQueue;
    oppositeCarQueue = &southQueue;
    travelDir = NORTH_DIRECTION;
    oppositeTravelDir = SOUTH_DIRECTION;
    lightColor = GREEN_COLOR;
    maxCarsTravelling = northSouthGreenTime;
  }
}

int IntersectionSimulationClass::advanceCarsInDirection(
                                 FIFOQueueClass<CarClass>& carQueue,
                                 string& travelDir,
                                 string& lightColor,
                                 int& maxCarsTravelling
                                )
{
  int numCarsTravelled = 0;        

  // Keep advancing until queue is empty, or driver decided not to go during,
  // or we have advanced the maximum number of cars
  while(numCarsTravelled < maxCarsTravelling &&
        carQueue.getNumElems() != 0 &&
        checkIfNextCarAdvances(lightColor, travelDir))
  {
    CarClass travellingCar;
    carQueue.dequeue(travellingCar);

    cout << "  Car #" << travellingCar.getId() 
         << " advances " << convertToLower(travelDir) 
         << "-bound on " << lightColor << endl;
    numCarsTravelled++;
  }

  updateTotalAdvanced(travelDir, numCarsTravelled);
  return numCarsTravelled;
}

bool IntersectionSimulationClass::checkIfNextCarAdvances(
                                            const string& lightColor,
                                            const string& travelDir
                                          )
{

  if(lightColor == GREEN_COLOR)
  {
    return true;
  }
  else
  {
    bool isAdvancing = getUniform(MIN_DECISION_VALUE,MAX_DECISION_VALUE) 
                                  <= percentCarsAdvanceOnYellow;
    // Light is yellow and driver decides to go
    if(isAdvancing)
    {
      cout << "  Next car will advance "
          << convertToLower(travelDir) << "-bound on " << YELLOW_COLOR << endl;
    }
    // Light is yellow and driver decides to not go
    else
    {
      cout << "  Next car will NOT advance "
          << convertToLower(travelDir) << "-bound on " << YELLOW_COLOR << endl;
    }

    return isAdvancing;
  }
}

void IntersectionSimulationClass::updateTotalAdvanced(const string& travelDir,
                                                      const int& numAdvanced)
{
  if(travelDir == EAST_DIRECTION)
  {
    numTotalAdvancedEast += numAdvanced;
  }
  else if(travelDir == WEST_DIRECTION)
  {
    numTotalAdvancedWest += numAdvanced;
  }
  else if(travelDir == NORTH_DIRECTION)
  {
    numTotalAdvancedNorth += numAdvanced;
  }
  else if(travelDir == SOUTH_DIRECTION)
  {
    numTotalAdvancedSouth += numAdvanced;
  }
}

void IntersectionSimulationClass::setNewLight(const int& eventTypeId)
{
  if(eventTypeId == EVENT_CHANGE_GREEN_EW)
  {
    currentLight = LIGHT_GREEN_EW;
  }
  else if(eventTypeId == EVENT_CHANGE_GREEN_NS)
  {
    currentLight = LIGHT_GREEN_NS;
  }
  else if(eventTypeId == EVENT_CHANGE_YELLOW_EW)
  {
    currentLight = LIGHT_YELLOW_EW;
  }
  else if(eventTypeId == EVENT_CHANGE_YELLOW_NS)
  {
    currentLight = LIGHT_YELLOW_NS;
  }
}

void IntersectionSimulationClass::printQueueLengthBeforeAdvance(
                                      const string& travelDir,
                                      const int& queueLength
                                    ) const
{
  std::cout << "  " << travelDir << "-bound queue length before advancing: "
            << queueLength << endl;
}

void IntersectionSimulationClass::printOnEmptyYellow(
                                    const string& travelDir
                                  ) const
{
  cout << "  No cars in "
       << convertToLower(travelDir) << "-bound queue waiting to advance!"
       << endl;
}

void IntersectionSimulationClass::printCarsTravelledAfterEvent(
                                    const string& travelDir,
                                    const int& numCarsTravelled,
                                    const string& lightColor,
                                    const int& queueLength
                                  )
{
  std::cout << "  At time " << currentTime << ", " << numCarsTravelled
            << " " << convertToLower(travelDir) 
            << "-bound cars advanced on "
            << lightColor << ", remaining queue length: " 
            << queueLength << endl;
}
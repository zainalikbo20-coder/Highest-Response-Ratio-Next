
#include <iostream>
using namespace std;

int main()
{
    string PID[5] = {"P1", "P2", "P3", "P4", "P5"};

    int AT[5] = {1, 3, 5, 7, 8};
    int BT[5] = {3, 6, 8, 4, 5};

    int CT[5], TAT[5], WT[5], RT[5];

    bool completed[5] = {false, false, false, false, false};

    int currentTime = 0;
    int completedCount = 0;

    // HRRN Scheduling
    while (completedCount < 5)
    {
        double highestRatio = -1;
        int selected = -1;

        // Find the process with the highest Response Ratio
        for (int i = 0; i < 5; i++)
        {
            if (AT[i] <= currentTime && completed[i] == false)
            {
                int waitingTime = currentTime - AT[i];

                double responseRatio =
                    (double)(waitingTime + BT[i]) / BT[i];

                if (responseRatio >= highestRatio)
                {
                    highestRatio = responseRatio;
                    selected = i;
                } // nested if
            }
        } // END OF FOR LOOP.

        // If no process has arrived, increase time
        if (selected == -1)
        {
            currentTime++;
            continue;
        } // outside for loop

        // Calculate RT, CT, TAT and WT
        RT[selected] = currentTime - AT[selected];

        currentTime = currentTime + BT[selected];

        CT[selected] = currentTime;

        TAT[selected] = CT[selected] - AT[selected];

        WT[selected] = TAT[selected] - BT[selected];

        completed[selected] = true;

        completedCount++;
    } //END OF WHILE LOOP

    // Display results
    cout << "PID\tAT\tBT\tCT\tTAT\tWT\tRT" << endl;

    for (int i = 0; i < 5; i++)
    {
        cout << PID[i] << "\t"
             << AT[i] << "\t"
             << BT[i] << "\t"
             << CT[i] << "\t"
             << TAT[i] << "\t"
             << WT[i] << "\t"
             << RT[i] << endl;
    }
    
    return 0;
}

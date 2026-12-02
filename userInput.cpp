#include <iostream>
#include <string>
using namespace std;

int main()
{
    int n;
    cout << "Enter the number of processes: ";
    cin >> n;

    // Create arrays with a maximum limit of n
    string PID[n];
    int AT[n], BT[n], CT[n], TAT[n], WT[n], RT[n];
    bool completed[n];

    cout << "\n--- Enter details ---" << endl;
    for (int i = 0; i < n; i++)
    {
        // Auto-generate names like P1, P2...
        PID[i] = "P" + to_string(i + 1); 
        completed[i] = false; // Initialize to false

        cout << "Arrival Time for " << PID[i] << ": ";
        cin >> AT[i];
        cout << "Burst Time for " << PID[i] << ": ";
        cin >> BT[i];
    }

    int currentTime = 0;
    int completedCount = 0;

    // HRRN Scheduling
    // Notice we use 'n' instead of 5 in the loops now
    while (completedCount < n)
    {
        double highestRatio = -1;
        int selected = -1;

        // Find the process with the highest Response Ratio
        for (int i = 0; i < n; i++)
        {
            if (AT[i] <= currentTime && completed[i] == false)
            {
                int waitingTime = currentTime - AT[i];
                double responseRatio = (double)(waitingTime + BT[i]) / BT[i];

                if (responseRatio > highestRatio)
                {
                    highestRatio = responseRatio;
                    selected = i;
                } // nested if
            }
        }

        // If no process has arrived, increase time
        if (selected == -1)
        {
            currentTime++;
            continue;
        }

        // Calculate RT, CT, TAT and WT
        RT[selected] = currentTime - AT[selected];
        currentTime = currentTime + BT[selected];
        CT[selected] = currentTime;
        TAT[selected] = CT[selected] - AT[selected];
        WT[selected] = TAT[selected] - BT[selected];
        completed[selected] = true;
        completedCount++;
    }  // inside while loop

    float totalTAT = 0;
    float totalWT = 0;
    // Display results
    cout << "\nPID\tAT\tBT\tCT\tTAT\tWT\tRT" << endl;
    for (int i = 0; i < n; i++)
    {
        cout << PID[i] << "\t"
             << AT[i] << "\t"
             << BT[i] << "\t"
             << CT[i] << "\t"
             << TAT[i] << "\t"
             << WT[i] << "\t"
             << RT[i] << endl;

             totalTAT = totalTAT + TAT[i];
            totalWT = totalWT + WT[i];
    }

    cout << "\nAverage Turnaround Time: " << (totalTAT / n) << endl;
    cout << "Average Waiting Time: " << (totalWT / n) << endl;
    
    return 0;
}
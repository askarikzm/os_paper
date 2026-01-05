#include <iostream>
using namespace std;

bool intcheck(bool arr[], int size) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == false)
            return false;
    }
    return true;
}

int main() {
    int process, resources;

    cout << "Enter the number of processes: ";
    cin >> process;

    cout << "Enter number of resources: ";
    cin >> resources;

    int instances[resources];

    cout << "Enter the number of instances for each resource:\n";
    for (int i = 0; i < resources; i++) {
        cout << "Instances of Resource R" << i + 1 << ": ";
        cin >> instances[i];
    }

    int allocation_matrix[process][resources];
    int max[process][resources];
    int Matrix_need[process][resources];

    cout << "\nEnter Allocation Matrix (" << process << " x " << resources << "):\n";
    for (int i = 0; i < process; i++) {
        for (int j = 0; j < resources; j++) {
            cin >> allocation_matrix[i][j];
        }
    }

    cout << "\nEnter Max Matrix (" << process << " x " << resources << "):\n";
    for (int i = 0; i < process; i++) {
        for (int j = 0; j < resources; j++) {
            cin >> max[i][j];
        }
    }

    for (int i = 0; i < process; i++) {
        for (int j = 0; j < resources; j++) {
            Matrix_need[i][j] = max[i][j] - allocation_matrix[i][j];
        }
    }

    int work[resources];

    for (int j = 0; j < resources; j++) {
        int allocated_sum = 0;
        for (int i = 0; i < process; i++) {
            allocated_sum += allocation_matrix[i][j];
        }
        work[j] = instances[j] - allocated_sum;
    }

    bool Finish[process];
    for (int i = 0; i < process; i++) Finish[i] = false;

    int safeSeq[process];
    int idx = 0;

    while (!intcheck(Finish, process)) {
        bool found = false;

        for (int i = 0; i < process; i++) {
            if (Finish[i] == false) {

                bool canRun = true;

                for (int j = 0; j < resources; j++) {
                    if (Matrix_need[i][j] > work[j]) {
                        canRun = false;
                        break;
                    }
                }

                if (canRun) {
                    for (int j = 0; j < resources; j++) {
                        work[j] += allocation_matrix[i][j];
                    }

                    safeSeq[idx++] = i;
                    Finish[i] = true;
                    found = true;
                }
            }
        }

        if (!found) {
            cout << "\nSystem is in UNSAFE state! No safe sequence exists.\n";
            return 0;
        }
    }

    cout << "\nSAFE Sequence: ";
    for (int i = 0; i < process; i++) {
        cout << "P" << safeSeq[i];
        if (i != process - 1) cout << " -> ";
    }
    cout << endl;

    return 0;
}

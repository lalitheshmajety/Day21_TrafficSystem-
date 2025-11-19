#include <stdio.h>
#include <stdlib.h>

#define MAX 30

void inputData(int vehID[], int speed[], int lane[], int *count)
{
    int i;
    printf("Enter number of vehicles (max 30): ");
    scanf("%d", count);
    if(*count>MAX)*count=MAX;

    for(i=0;i<*count;i++)
    {
        printf("Vehicle ID: ");
        scanf("%d",&vehID[i]);

        do{
            printf("Speed: ");
            scanf("%d",&speed[i]);
        }while(speed[i]<=0);

        do{
            printf("Lane (1-4): ");
            scanf("%d",&lane[i]);
        }while(lane[i]<1||lane[i]>4);
    }
}

int countSpeedViolations(int speed[],int count)
{
    int i,v=0;
    for(i=0;i<count;i++)
        if(speed[i]>80)v++;
    return v;
}

int countLaneViolations(int vehID[],int lane[],int count)
{
    int i,v=0;
    for(i=0;i<count;i++)
        if(vehID[i]%4!=lane[i])v++;
    return v;
}

int busiestLane(int laneCount[])
{
    int i,max=0;
    for(i=1;i<4;i++)
        if(laneCount[i]>laneCount[max])max=i;
    return max+1;
}

int leastBusyLane(int laneCount[])
{
    int i,min=0;
    for(i=1;i<4;i++)
        if(laneCount[i]<laneCount[min])min=i;
    return min+1;
}

void displayReport(int vehID[],int speed[],int lane[],int count)
{
    int i;
    printf("\nVehID  Speed  Lane  SpeedV  LaneV\n");
    for(i=0;i<count;i++)
        printf("%d   %d    %d     %d       %d\n",
               vehID[i],speed[i],lane[i],
               speed[i]>80,
               vehID[i]%4!=lane[i]);
}

int main()
{
    int vehID[MAX],speed[MAX],lane[MAX],laneCount[4]={0};
    int count,i;

    inputData(vehID,speed,lane,&count);

    for(i=0;i<count;i++)
        laneCount[lane[i]-1]++;

    printf("\nTotal Speed Violations: %d",
           countSpeedViolations(speed,count));

    printf("\nTotal Lane Violations: %d",
           countLaneViolations(vehID,lane,count));

    printf("\nBusiest Lane: %d",busiestLane(laneCount));
    printf("\nLeast Busy Lane: %d",leastBusyLane(laneCount));
    printf("\nTotal Traffic Volume: %d",count);

    displayReport(vehID,speed,lane,count);

    return 0;
}

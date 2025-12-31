#include<stdio.h>
#include<stdbool.h>

bool issafe(int prob[9][9],int row,int col,int num)
{
    for(int i=0;i<9;i++)
    {
        if(prob[row][i] == num)
        {
        return false;
        }

    }
    for(int i=0;i<9;i++)
    {
        if(prob[i][col]==num)
        {
        return false;
        }
    }

    int startp = row - row %3;
    int endp = col - col%3;
    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            if(prob[i+startp][j+endp] == num)
            {
            return false;
            }
        }
    }
    return true;
}

bool solve(int prob[9][9],int row,int col)
{
    if(row==9)
    return true;

    if(col==9)
    {
        return solve(prob,row+1,0);
    }

    if(prob[row][col]!=0)
    {
        return solve(prob,row,col+1);
    }

    for(int num =1;num <=9;num++)
    {
        if(issafe(prob,row,col,num))
        {
            prob[row][col] = num;

            if(solve(prob,row,col+1))
            {
                return true ;
            }
            prob[row][col]=0;
        }
    }
    return false;
}

int  main()
{
  int prob[9][9] ={
       {5,3,0,0,7,0,0,0,0},
        {6,0,0,1,9,5,0,0,0},
        {0,9,8,0,0,0,0,6,0},
        {8,0,0,0,6,0,0,0,3},
        {4,0,0,8,0,3,0,0,1},
        {7,0,0,0,2,0,0,0,6},
        {0,6,0,0,0,0,2,8,0},
        {0,0,0,4,1,9,0,0,5},
        {0,0,0,0,8,0,0,7,9}
    };

    printf("original problem is\n ");
    for(int i=0;i<9;i++)
    {
        for(int j=0;j<9;j++)
        {
           printf("%d ",prob[i][j]) ;
           if((j+1)%3==0 && j!=8)
           printf("| ");
        }
    printf("\n");
    if((i + 1)%3 == 0 && i!=8)
    printf("------+-------+------\n");
    }
    printf("solving...");
 
    if(solve(prob,0,0))
    {
        printf(" \nproblem solved\n");
         for(int i=0;i<9;i++)
    {
        for(int j=0;j<9;j++)
        {
           printf("%d ",prob[i][j]) ;
           if((j+1)%3==0 && j!=8)
           printf("| ");
        }
    printf("\n");
    if((i + 1)%3 == 0 && i!=8)
    printf("------+-------+------\n");
    }

    }
    else
    {
        printf("no solution exists\n");
    }
    return 0;
}

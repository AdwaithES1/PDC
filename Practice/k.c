#include <stdio.h>
#include <mpi.h>

int main(int argc , char **argv){
    int N;
    double *A;
    double *x;
    double *y;
    int rank, nprocs;
    double *local_A;
    double *local_y;
    int rows_per_proc;
    int local_matrix_size;

    MPI_Initialize();
    MPI_Comm_rank(MPI_COMM_WORLS, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);

    if(rank == 0){
        fprintf("Enter the dimension of matrix");
        scanf("%d",&N);
        if(N<3){
            printf("Enter larger value");
            MPI_Abort(MPI_COMM_WORLD,1);
        }
        if(N%nprocs !0){
            fprintf("Values entered as N must be a devidable by nprocs");
            MPI_Abort(MPI_COMM_WORLD,1);
        }
    }
}
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct Square_Matrix
{
    int n;
    int A[100][100];
};

void display(struct Square_Matrix m)
{
    for (int i = 1; i <= m.n; i++)
    {
        for (int j = 1; j <= m.n; j++)
            printf("%d ", m.A[i][j]);
        printf("\n");
    }
}

void create(struct Square_Matrix *m, int d)
{
    m->n = d;
    for (int i = 1; i <= d; i++)
        for (int j = 1; j <= d; j++)
        {
            printf("Enter A[%d][%d] = ", i, j);
            scanf("%d", &m->A[i][j]);
        }
}

void add(struct Square_Matrix A, struct Square_Matrix B, struct Square_Matrix *C)
{
    C->n = A.n;
    for (int i = 1; i <= A.n; i++)
        for (int j = 1; j <= A.n; j++)
            C->A[i][j] = A.A[i][j] + B.A[i][j];
}

void subtract(struct Square_Matrix A, struct Square_Matrix B, struct Square_Matrix *C)
{
    C->n = A.n;
    for (int i = 1; i <= A.n; i++)
        for (int j = 1; j <= A.n; j++)
            C->A[i][j] = A.A[i][j] - B.A[i][j];
}

void Multiply(struct Square_Matrix A, struct Square_Matrix B, struct Square_Matrix *C)
{
    C->n = A.n;
    for (int i = 1; i <= A.n; i++)
        for (int j = 1; j <= A.n; j++)
        {
            C->A[i][j] = 0;
            for (int k = 1; k <= A.n; k++)
                C->A[i][j] += A.A[i][k] * B.A[k][j];
        }
}

void transpose(struct Square_Matrix A)
{
    for (int i = 1; i <= A.n; i++)
    {
        for (int j = 1; j <= A.n; j++)
            printf("%d ", A.A[j][i]);
        printf("\n");
    }
}

int is_identity(struct Square_Matrix A)
{
    int check = 1;
    for (int i = 1; i <= A.n; i++)
        for (int j = 1; j <= A.n; j++)
        {
            if (i == j && A.A[i][j] != 1)
                check = 0;
            if (i != j && A.A[i][j] != 0)
                check = 0;
        }

    printf(check ? "Yes, Identity Matrix\n" : "No, Not Identity Matrix\n\n");
    return check;
}

int is_null(struct Square_Matrix A)
{
    int check = 1;
    for (int i = 1; i <= A.n; i++)
        for (int j = 1; j <= A.n; j++)
            if (A.A[i][j] != 0)
                check = 0;

    printf(check ? "Yes, Null Matrix\n" : "No, Not Null Matrix\n\n");
    return check;
}

int is_diagonal(struct Square_Matrix A)
{
    int check = 1;
    for (int i = 1; i <= A.n; i++)
        for (int j = 1; j <= A.n; j++)
            if (i != j && A.A[i][j] != 0)
                check = 0;

    printf(check ? "Yes, Diagonal Matrix\n" : "No, Not Diagonal Matrix\n\n");
    return check;
}

int is_scalar(struct Square_Matrix A)
{
    int check = 1;
    int value = A.A[1][1];

    for (int i = 1; i <= A.n; i++)
        for (int j = 1; j <= A.n; j++)
        {
            if (i == j && A.A[i][j] != value)
                check = 0;
            if (i != j && A.A[i][j] != 0)
                check = 0;
        }

    printf(check ? "Yes, Scalar Matrix\n" : "No, Not Scalar Matrix\n\n");
    return check;
}

int is_symmetric(struct Square_Matrix A)
{
    int check = 1;
    for (int i = 1; i <= A.n; i++)
        for (int j = 1; j <= A.n; j++)
            if (A.A[i][j] != A.A[j][i])
                check = 0;

    printf(check ? "Yes, Symmetric Matrix\n" : "No, Not Symmetric Matrix\n\n");
    return check;
}

int is_skew(struct Square_Matrix A)
{
    int check = 1;
    for (int i = 1; i <= A.n; i++)
        for (int j = 1; j <= A.n; j++)
            if (A.A[i][j] != -A.A[j][i])
                check = 0;

    printf(check ? "Yes, Skew Symmetric Matrix\n\n" : "No, Not Skew Symmetric\n\n");
    return check;
}

int is_upper(struct Square_Matrix A)
{
    int check = 1;
    for (int i = 2; i <= A.n; i++)
        for (int j = 1; j < i; j++)
            if (A.A[i][j] != 0)
                check = 0;

    printf(check ? "Yes, Upper Triangular\n\n" : "No, Not Upper Triangular\n");
    return check;
}

int is_lower(struct Square_Matrix A)
{
    int check = 1;
    for (int i = 1; i <= A.n; i++)
        for (int j = i + 1; j <= A.n; j++)
            if (A.A[i][j] != 0)
                check = 0;

    printf(check ? "Yes, Lower Triangular\n\n" : "No, Not Lower Triangular\n");
    return check;
}

int determinant(struct Square_Matrix A, int n)
{
    int det = 0;

    if (n == 1)
        return A.A[1][1];

    struct Square_Matrix temp;
    temp.n = n - 1;

    for (int p = 1; p <= n; p++)
    {
        int h = 1;

        for (int i = 2; i <= n; i++)
        {
            int k = 1;
            for (int j = 1; j <= n; j++)
            {
                if (j == p)
                    continue;
                temp.A[h][k] = A.A[i][j];
                k++;
            }
            h++;
        }

        if (p % 2 == 1)
            det += A.A[1][p] * determinant(temp, n - 1);
        else
            det -= A.A[1][p] * determinant(temp, n - 1);
    }

    return det;
}

int main()
{
    struct Square_Matrix A, B, C;
    int d, choice;

    printf("Enter dimension: ");
    scanf("%d", &d);

    printf("For Matrix A:\n\n");
    create(&A, d);

    do
    {
        printf("\n  MENU    \n\n");
        printf("1.Add\n\n2.Subtract\n\n3.Multiply\n\n4.Transpose\n\n");
        printf("5.Identity\n\n6.Null\n\n7.Diagonal\n\n8.Scalar\n\n");
        printf("9.Symmetric\n\n10.Skew Symmetric\n\n11.Upper\n\n12.Lower\n\n");
        printf("13.Determinant\n\n14.Display\n\n15.Exit\n\n");
        printf("Enter Your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("For Matrix B:\n\n");
            create(&B, d);
            add(A, B, &C);
            display(C);
            break;

        case 2:
            printf("For Matrix B:\n\n");
            create(&B, d);
            subtract(A, B, &C);
            display(C);
            break;

        case 3:
            printf("For Matrix B:\n\n");
            create(&B, d);
            Multiply(A, B, &C);
            display(C);
            break;

        case 4:
            transpose(A);
            break;

        case 5:
            is_identity(A);
            break;

        case 6:
            is_null(A);
            break;

        case 7:
            is_diagonal(A);
            break;

        case 8:
            is_scalar(A);
            break;

        case 9:
            is_symmetric(A);
            break;

        case 10:
            is_skew(A);
            break;

        case 11:
            is_upper(A);
            break;

        case 12:
            is_lower(A);
            break;

        case 13:
            printf("Determinant = %d\n", determinant(A, A.n));
            break;

        case 14:
            display(A);
            break;

        case 15:
            printf("Exiting...\n");
            break;

        default:
            printf("Invalid Choice\n");
        }

    } while (choice != 15);

    return 0;
}
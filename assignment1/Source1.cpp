#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <array>
#include <vector>
#include <numeric>
#include <cstdint>
#include <limits>


std::vector<int> exchangesort(std::vector<int> S)
{
	std::vector<int> S_nondecreasing = S;
	int n = S_nondecreasing.size();
	for (int i = 0; i < n; i++)
	{
		for (int j = i+1; j < n; j++)
		{
			if (S_nondecreasing[j] < S_nondecreasing[i])
			{
				int temp = S_nondecreasing[j];
				S_nondecreasing[j] = S_nondecreasing[i];
				S_nondecreasing[i] = temp;
			}
		}
	}
	return S_nondecreasing;
}

void merge(std::vector<int>& A, int p, int q, int r)
{
	int nL = q - p + 1;
	int nR = r - q;
	std::vector<int> L;
	for (int iL = 0; iL < nL; iL++) {
		L.push_back(A[p+iL]);
	}
	std::cout << "L: ";
	for (int l : L)
		std::cout << l << ' ';
	std::cout << '\n';

	std::vector<int> R;
	for (int jR = 0; jR < nR; jR++) {
		R.push_back(A[q + jR + 1]);
	}
	std::cout << "R: ";
	for (int r : R)
		std::cout << r << ' ';
	std::cout << '\n';

	int i = 0;
	int j = 0;
	int k = p;

	while (i < nL && j < nR)
	{
		if (L[i] <= R[j])
		{
			A[k] = L[i];
			i++;
		}
		else
		{
			A[k] = R[j];
			j++;
		}
		k++;
	}

	while (i < nL) 
	{
		A[k] = L[i];
		i++;
		k++;
	}

	while (j < nR)
	{
		A[k] = R[j];
		j++;
		k++;
	}

}

void merge_sort(std::vector<int>& A, int p, int r)
{
	if (p >= r) return;
	int q = std::midpoint(p, r);
	merge_sort(A, p, q);
	merge_sort(A, q + 1, r);
	merge(A, p, q, r);
}

int partition(std::vector<int>& A, int p, int r)
{
	int x = A[r];
	int i = p - 1;
	for (int j = p; j < r; j++)
	{
		if (A[j] < x)
		{
			i++;
			int temp = A[i];
			A[i] = A[j];
			A[j] = temp;
		}
	}
	int temp2 = A[i + 1];
	A[i + 1] = A[r];
	A[r] = temp2;
	return i + 1;
}

void quick_sort(std::vector<int>& A, int p, int r)
{
	if (p < r)
	{
		int q = partition(A, p, r);
		quick_sort(A, p, q - 1);
		quick_sort(A, q + 1, r);
	}
}

int main(void)
{
	const std::vector<int> S = { 12, 3, 7, 9, 14, 6, 11, 2 };
	std::cout << "Original S = : ";
	for (int n : S)
	{
		std::cout << n << ' ';
	}
	std::cout << '\n';

	std::vector<int> S_sorted_ex = exchangesort(S);
	std::cout << "Exchange sort result : ";
	for (int n : S_sorted_ex)
	{
		std::cout << n << ' ';
	}
	std::cout << '\n';

	std::cout << "Start merge sort" << '\n';
	std::vector<int> S_sorted_ms = S;
	merge_sort(S_sorted_ms,0,size(S)-1);
	std::cout << "Merge sort result : ";
	for (int n : S_sorted_ms)
	{
		std::cout << n << ' ';
	}
	std::cout << '\n';

	std::cout << "Start quick sort with pivot = last element" << '\n';
	std::vector<int> S_sorted_qs1 = S;
	quick_sort(S_sorted_qs1, 0, size(S) - 1);
	std::cout << "Quick sort result : ";
	for (int n : S_sorted_qs1)
	{
		std::cout << n << ' ';
	}
	std::cout << '\n';
}
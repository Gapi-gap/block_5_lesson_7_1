#include<iostream>
#include<fstream>
#include<string>

int** NewArray(int size)
{
	int** arr = new int* [size];
	for (int i = 0; i < size; i++)
	{
		arr[i] = new int[size];
	}
	return arr;
}

int** Initalizator( std::ifstream& file,int&size)
{
	std::string str_size;
	getline(file, str_size);
	size = std::stoi(str_size);
	int** arr = NewArray(size);
	std::string str_edge;
	int index_down = 0;
	while (getline(file, str_edge))
	{
		int index_right = 0;
		for (const char ch : str_edge)
		{
			if (ch == ' ')
				continue;
			int value;
			if (ch == 48)
				value = 0;
			else if (ch == 49)
				value = 1;
			arr[index_down][index_right] = value;
			index_right++;
		}
		index_down++;
	}

	return arr;
}

void DeleteArray(int** arr, int size)
{
	for (int i = 0; i < size; ++i)
	{
		delete[]arr[i];
	}
	delete[]arr;
	std::cout << "Массив удален";
}

void PrintArray(int** arr, int size)
{
	for (int i = 0; i < size; i++)
	{
		for (int j = 0; j < size; j++)
		{
			std::cout << arr[i][j] << " ";
		}
		std::cout << std::endl;
	}
}

void GraphTraversal(int**arr, int size, bool*check,int index)
{
	std::cout << index + 1 << " ";
	//if (check[index] == true)
	//	std::cout << "Вершина посещена" << std::endl;
	
	check[index] = true;
	for (int i = 0; i < size; i++)
	{
		
		if (arr[index][i] == 0)
			continue;
		if (check[i] == true)
			continue;
		//check[i] = true;
		GraphTraversal(arr, size, check, i);
	}
}

bool CheckArray(bool* arr, int size)
{
	for (int i = 0; i < size; i++)
	{
		if (arr[i] == false)
			return false;
	}
	return true;
}

int main()
{
	setlocale(LC_ALL, "ru");
	std::ifstream file("input.txt");
	if (!file.is_open())
		return EXIT_FAILURE;
	else
		std::cout << "input открыт" << std::endl;
	int size;
	int** graph = Initalizator(file,size);
	file.close();
	PrintArray(graph, size);
	std::cout << std::endl;
	bool* check = new bool[size] {false};

	for (int i = 0; i < size; i++)
	{
		if (CheckArray(check, size))
			break;
		if (check[i] == true)
			continue;
		GraphTraversal(graph, size, check, i);
	}
	std::cout << std::endl;
	delete[]check;
	DeleteArray(graph, size);
	return EXIT_SUCCESS;
}
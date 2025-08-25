#pragma once

#include <stdio.h>
#include "Supermarket.h"
#include "Customer.h"


typedef unsigned char BYTE;

int		saveSuperMarketToFile(const SuperMarket* pMarket, const char* fileName,
	const char* customersFileName);
int		loadSuperMarketFromFile(SuperMarket* pMarket, const char* fileName,
	const char* customersFileName);
int		saveCustomersToTextFile(const Customer* customerArr, int customerCount,
	const char* customersFileName);
Customer* loadCustomersFromTextFile(const char* customersFileName, int* pCount);
void		freeCustomerCloseFile(Customer* customerArr, int customerIndex, FILE* fp);
int	 saveProductToBinaryFileCompressed(const Product* pProduct, FILE* fp);
int	saveProductArrToBinaryFileCompressed(const char* fileName, const SuperMarket* pMarket);
Product* readProductFromBinaryFileCompressed(FILE* fp);
int createProductArrFromFileCompressed(SuperMarket* pMarket, const char* fileName);
int loadSuperMarketFromFileCompressed(SuperMarket* pMarket, const char* fileName,
	const char* customersFileName);
int saveSuperMarket(const SuperMarket* pMarket, const char* fileName,
	const char* customersFileName, int choice);
int saveSuperMarketToFileCompressed(const SuperMarket* pMarket, const char* fileName,
	const char* customersFileName);





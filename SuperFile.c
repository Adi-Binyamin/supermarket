#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "General.h"
#include "FileHelper.h"
#include "SuperFile.h"
#include "Product.h"
#include "myMacros.h"
int saveSuperMarket(const SuperMarket* pMarket, const char* fileName,
	const char* customersFileName,int choice) {
	if (choice == 0) { 
		if (saveSuperMarketToFile(pMarket, fileName, customersFileName))return 1;
		return 0;
	}
	else if (choice == 1) {
		if (saveSuperMarketToFileCompressed(pMarket, fileName, customersFileName))return 1;
		return 0;
	}
	return 1;
}
int saveSuperMarketToFileCompressed(const SuperMarket* pMarket, const char* fileName,
	const char* customersFileName) {
	if (!saveProductArrToBinaryFileCompressed(fileName, pMarket))return 0;
	if (!saveCustomersToTextFile(pMarket->customerArr, pMarket->customerCount, customersFileName))return 0;
	return 1;
}
int	saveSuperMarketToFile(const SuperMarket* pMarket, const char* fileName,
	const char* customersFileName)
{
	FILE* fp;
	fp = fopen(fileName, "wb");
	if (!fp) {
		printf("Error open supermarket file to write\n");
		return 0;
	}

	if (!writeStringToFile(pMarket->name, fp, "Error write supermarket name\n"))
	{
		fclose(fp);
		return 0;
	}

	if (!writeIntToFile(pMarket->productCount, fp, "Error write product count\n"))
	{
		fclose(fp);
		return 0;
	}

	for (int i = 0; i < pMarket->productCount; i++)
	{
		if (!saveProductToFile(pMarket->productArr[i], fp))
		{
			fclose(fp);
			return 0;
		}
	}

	fclose(fp);

	saveCustomersToTextFile(pMarket->customerArr, pMarket->customerCount, customersFileName);

	return 1;
}

int	loadSuperMarketFromFile(SuperMarket* pMarket, const char* fileName,
	const char* customersFileName)
{
	FILE* fp;
	fp = fopen(fileName, "rb");
	if (!fp)
	{
		printf("Error open company file\n");
		return 0;
	}
	pMarket->name = readStringFromFile(fp, "Error reading supermarket name\n");
	if (!pMarket->name)CLOSE_RETURN_0(fp);
	int count;

	if (!readIntFromFile(&count, fp, "Error reading product count\n"))FREE_CLOSE_FILE_RETURN_0(pMarket->name, fp);
	pMarket->productArr = (Product**)malloc(count * sizeof(Product*));
	if (!pMarket->productArr)FREE_CLOSE_FILE_RETURN_0(pMarket->name, fp);
	pMarket->productCount = count;

	for (int i = 0; i < count; i++)
	{
		pMarket->productArr[i] = (Product*)malloc(sizeof(Product));
		if (!pMarket->productArr[i])
		{
			free(pMarket->name);
			fclose(fp);
			return 0;
		}

		if (!loadProductFromFile(pMarket->productArr[i], fp))
		{
			free(pMarket->productArr[i]);
			free(pMarket->name);
			fclose(fp);
			return 0;
		}
	}


	fclose(fp);

	pMarket->customerArr = loadCustomersFromTextFile(customersFileName, &pMarket->customerCount);
	CHECK_RETURN_0(pMarket->customerArr);
	/*if (!pMarket->customerArr)
		return 0;*/

	return	1;

}
int	loadSuperMarketFromFileCompressed(SuperMarket* pMarket, const char* fileName,
	const char* customersFileName) {
	if (!createProductArrFromFileCompressed(pMarket, fileName))return 0;
	pMarket->customerArr = loadCustomersFromTextFile(customersFileName, &pMarket->customerCount);
	CHECK_RETURN_0(pMarket->customerArr);
	//if (!pMarket->customerArr)return 0;
	return 1;
}
int	saveCustomersToTextFile(const Customer* customerArr, int customerCount, const char* customersFileName)
{
	FILE* fp;

	fp = fopen(customersFileName, "w");
	if (!fp) {
		printf("Error opening customers file to write\n");
		return 0;
	}

	fprintf(fp, "%d\n", customerCount);
	for (int i = 0; i < customerCount; i++)
		customerArr[i].vTable.saveToFile(&customerArr[i], fp);

	fclose(fp);
	return 1;
}

Customer* loadCustomersFromTextFile(const char* customersFileName, int* pCount)
{
	FILE* fp;

	fp = fopen(customersFileName, "r");
	/*if (!fp) {
		printf("Error open customers file to write\n");
		return NULL;
	}*/
	CHECK_MSG_RETURN_0(fp);
	Customer* customerArr = NULL;
	int customerCount;

	fscanf(fp, "%d\n", &customerCount);

	if (customerCount > 0)
	{
		customerArr = (Customer*)calloc(customerCount, sizeof(Customer)); //cart will be NULL!!!
		if (!customerArr)
		{
			fclose(fp);
			return NULL;
		}

		for (int i = 0; i < customerCount; i++)
		{
			if (!loadCustomerFromFile(&customerArr[i], fp))
			{
				freeCustomerCloseFile(customerArr, i, fp);
				return NULL;
			}
		}
	}

	fclose(fp);
	*pCount = customerCount;
	return customerArr;
}


void freeCustomerCloseFile(Customer* customerArr, int count, FILE* fp)
{
	for (int i = 0; i < count; i++)
	{
		free(customerArr[i].name);
		customerArr[i].name = NULL;
		if (customerArr[i].pDerivedObj)
		{
			free(customerArr[i].pDerivedObj);
			customerArr[i].pDerivedObj = NULL;
		}
	}
	free(customerArr);
	fclose(fp);
}
Product* readProductFromBinaryFileCompressed(FILE* fp)
{
	Product* pProduct = (Product*)malloc(sizeof(Product));
	if (!pProduct)return NULL;
	if (!readBarcodeAndNameLen(pProduct, fp)) { 
		free(pProduct);
		return NULL;
	}
	if (!readAmountAndPrice(pProduct, fp)) { 
		free(pProduct);
		return NULL;
	}
	if (!readDate(pProduct, fp)) { 
		free(pProduct);
		return NULL;
	}
	return pProduct;
}
int	saveProductArrToBinaryFileCompressed(const char* fileName, const SuperMarket* pMarket)
{
	FILE* fp;
	fp = fopen(fileName, "wb");
	if (!fp)return 0;
	if (!writeProductsCountAndSuperName(pMarket,fp)) {
		fclose(fp);
		return 0; }
	for (int i = 0; i < pMarket->productCount; i++)
	{
		if (!saveProductToBinaryFileCompressed(pMarket->productArr[i],fp))CLOSE_RETURN_0(fp);
	}
	fclose(fp);
	return 1;
}
int	 saveProductToBinaryFileCompressed(const Product* pProduct, FILE* fp)
{
	if (!writeBrcodeData(pProduct, fp))return 0;
	if (!writeAmountAndPriceData(pProduct, fp))return 0;
	if (!writeDateData(pProduct, fp))return 0;
	return 1;
}
int createProductArrFromFileCompressed(SuperMarket* pMarket,const char* fileName)
{
	FILE* fp;
	fp = fopen(fileName, "rb");
	if (!fp)return 0; 
	if (!readProductsCountAndSuperName(pMarket, fp))CLOSE_RETURN_0(fp);
	pMarket->productArr = (Product**)malloc(sizeof(Product*) * pMarket->productCount);
	if (!pMarket->productArr)FREE_CLOSE_FILE_RETURN_0(pMarket->name, fp);
	for (int i = 0; i < pMarket->productCount; i++)
	{
		pMarket->productArr[i] = readProductFromBinaryFileCompressed(fp);
		if (!pMarket->productArr[i])
		{
			freeProductsForBfile(pMarket, i);
			free(pMarket->name);
			//fclose(fp);
			//return 0;
			CLOSE_RETURN_0(fp);
		}
	}
	fclose(fp);
	return 1;
}
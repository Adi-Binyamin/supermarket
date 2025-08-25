#pragma once
#include "Product.h"
#include "Supermarket.h"
#define MIN_YEAR 2024

typedef unsigned char BYTE;
int		writeStringToFile(const char* str, FILE* fp, const char* msg);
int		writeCharsToFile(const char* arr, int size, FILE* fp, const char* msg);
int		writeIntToFile(int val, FILE* fp, const char* msg);
int		writeFloatToFile(float val, FILE* fp, const char* msg);

char*	readStringFromFile(FILE* fp, const char* msg);
char*	readDynStringFromTextFile(FILE* fp);
int		readFixSizeStrFromFile(char* arr, FILE* fp, const char* msg);
int		readCharsFromFile(char* arr, int size, FILE* fp, const char* msg);
int		readIntFromFile(int* val, FILE* fp, const char* msg);
int		readFloatFromFile(float* val, FILE* fp, const char* msg);
int writeDateData(const Product* pProduct, FILE* fp);
int writeAmountAndPriceData(const Product* pProduct, FILE* fp);
int writeBrcodeData(const Product* pProduct, FILE* fp);
int writeProductsCountAndSuperName(const SuperMarket* pMarket, FILE* fp);
int readBarcodeAndNameLen(Product* pProduct, FILE* fp);
int readAmountAndPrice(Product* pProduct, FILE* fp);
int readDate(Product* pProduct, FILE* fp);
int readProductsCountAndSuperName(SuperMarket* pMarket, FILE* fp);

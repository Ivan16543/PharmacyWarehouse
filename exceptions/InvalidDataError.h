#pragma once
#include "PharmacyException.h"

class InvalidDataError : public PharmacyException {
public:
    using PharmacyException::PharmacyException;
};
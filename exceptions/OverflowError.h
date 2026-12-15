#pragma once
#include "PharmacyException.h"

class OverflowError : public PharmacyException {
public:
    using PharmacyException::PharmacyException;
};
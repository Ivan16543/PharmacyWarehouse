#pragma once
#include "PharmacyException.h"

class IndexError : public PharmacyException {
public:
    using PharmacyException::PharmacyException;
};
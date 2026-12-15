#pragma once
#include "PharmacyException.h"

class ExpiredError : public PharmacyException {
public:
    using PharmacyException::PharmacyException;
};
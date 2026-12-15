#pragma once
#include "PharmacyException.h"

class NotFoundError : public PharmacyException {
public:
    using PharmacyException::PharmacyException;
};
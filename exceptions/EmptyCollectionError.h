#pragma once
#include "PharmacyException.h"

class EmptyCollectionError : public PharmacyException {
public:
    using PharmacyException::PharmacyException;
};
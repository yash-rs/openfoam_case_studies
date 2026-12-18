#ifndef tractionFreeFvPatchVectorField_H
#define tractionFreeFvPatchVectorField_H

#include "fixedGradientFvPatchFields.H"
#include "volFields.H"

namespace Foam
{

class tractionFreeFvPatchVectorField : public fixedGradientFvPatchVectorField
{
    const volScalarField& p_;
    scalar nu_;

public:
    TypeName("tractionFree");

    // Constructors
    tractionFreeFvPatchVectorField(
        const fvPatch&,
        const DimensionedField<vector, volMesh>&
    );

    tractionFreeFvPatchVectorField(
        const fvPatch&,
        const DimensionedField<vector, volMesh>&,
        const dictionary&
    );

    // Functions
    virtual void updateCoeffs() override;
    virtual void write(Ostream&) const override;
};

}

#endif

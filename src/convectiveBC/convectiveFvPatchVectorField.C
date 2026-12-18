#include "tractionFreeFvPatchVectorField.H"
#include "addToRunTimeSelectionTable.H"
#include "volFields.H"
#include "surfaceFields.H"

namespace Foam
{

defineTypeNameAndDebug(tractionFreeFvPatchVectorField, 0);
addToRunTimeSelectionTable(fvPatchVectorField, tractionFreeFvPatchVectorField, dictionary);

// Constructors
tractionFreeFvPatchVectorField::tractionFreeFvPatchVectorField(
    const fvPatch& p,
    const DimensionedField<vector, volMesh>& iF
)
:
fixedGradientFvPatchVectorField(p, iF),
p_(iF.db().lookupObject<volScalarField>("p")),
nu_(0.0)
{}

tractionFreeFvPatchVectorField::tractionFreeFvPatchVectorField(
    const fvPatch& p,
    const DimensionedField<vector, volMesh>& iF,
    const dictionary& dict
)
:
fixedGradientFvPatchVectorField(p, iF),
p_(iF.db().lookupObject<volScalarField>("p")),
nu_(readScalar(dict.lookup("nu")))
{}

void tractionFreeFvPatchVectorField::updateCoeffs()
{
    if (updated()) return;

    const vectorField n = patch().nf(); // normal vectors
    const scalarField& pBoundary = p_.boundaryField()[patch().index()];

    this->gradient() = (pBoundary / nu_) * n;

    fixedGradientFvPatchVectorField::updateCoeffs();
}

void tractionFreeFvPatchVectorField::write(Ostream& os) const
{
    fixedGradientFvPatchVectorField::write(os);
    os.writeKeyword("nu") << nu_ << token::END_STATEMENT << nl;
}

}
 
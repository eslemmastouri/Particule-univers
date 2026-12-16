#include "univers.hxx"

#include <fstream>
#include <iomanip>
#include <limits>
#include <locale>
#include <stdexcept>
#include <string>

void Univers::sauvegarderVTK(const std::string& nomFichier) const {
    std::ofstream fichier(nomFichier);
    if (!fichier) {
        throw std::runtime_error("Impossible d'ouvrir le fichier : " + nomFichier);
    }

    // Toujours utiliser le point decimal et conserver la precision des double.
    fichier.imbue(std::locale::classic());
    fichier << std::setprecision(std::numeric_limits<double>::max_digits10);

    fichier << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
            << "<VTKFile type=\"UnstructuredGrid\" version=\"0.1\" "
               "byte_order=\"LittleEndian\">\n"
            << "  <UnstructuredGrid>\n"
            << "    <Piece NumberOfPoints=\"" << particules.size()
            << "\" NumberOfCells=\"0\">\n"
            << "      <Points>\n"
            << "        <DataArray type=\"Float64\" Name=\"Position\" "
               "NumberOfComponents=\"3\" format=\"ascii\">\n";

    for (const auto& p : particules) {
        const Vector3D position = p.getPosition();
        fichier << "          " << position.x << ' ' << position.y
                << ' ' << position.z << '\n';
    }

    fichier << "        </DataArray>\n"
            << "      </Points>\n"
            << "      <PointData Vectors=\"Velocity\" Scalars=\"Masse\">\n"
            << "        <DataArray type=\"Float64\" Name=\"Velocity\" "
               "NumberOfComponents=\"3\" format=\"ascii\">\n";

    for (const auto& p : particules) {
        const Vector3D vitesse = p.getSpeed();
        fichier << "          " << vitesse.x << ' ' << vitesse.y
                << ' ' << vitesse.z << '\n';
    }

    fichier << "        </DataArray>\n"
            << "        <DataArray type=\"Float64\" Name=\"Masse\" "
               "NumberOfComponents=\"1\" format=\"ascii\">\n";

    for (const auto& p : particules) {
        fichier << "          " << p.getMasse() << '\n';
    }

    fichier << "        </DataArray>\n"
            << "        <DataArray type=\"Int32\" Name=\"Id\" "
               "NumberOfComponents=\"1\" format=\"ascii\">\n";

    for (const auto& p : particules) {
        fichier << "          " << p.getId() << '\n';
    }

    fichier << "        </DataArray>\n"
            << "        <DataArray type=\"Int32\" Name=\"Categorie\" "
               "NumberOfComponents=\"1\" format=\"ascii\">\n";

    for (const auto& p : particules) {
        fichier << "          " << p.getCategory() << '\n';
    }

    // Les cellules VTK decrivent un maillage : elles sont vides ici.
    // Elles sont distinctes des cellules utilisees pour calculer les forces.
    fichier << "        </DataArray>\n"
            << "      </PointData>\n"
            << "      <CellData/>\n"
            << "      <Cells>\n"
            << "        <DataArray type=\"Int32\" Name=\"connectivity\" "
               "format=\"ascii\"/>\n"
            << "        <DataArray type=\"Int32\" Name=\"offsets\" "
               "format=\"ascii\"/>\n"
            << "        <DataArray type=\"UInt8\" Name=\"types\" "
               "format=\"ascii\"/>\n"
            << "      </Cells>\n"
            << "    </Piece>\n"
            << "  </UnstructuredGrid>\n"
            << "</VTKFile>\n";

    // La fermeture force aussi l'ecriture des donnees encore en tampon.
    fichier.close();
    if (!fichier) {
        throw std::runtime_error("Erreur d'ecriture du fichier : " + nomFichier);
    }
}

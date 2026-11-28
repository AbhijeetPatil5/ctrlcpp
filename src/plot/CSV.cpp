#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <ctrlcpp/plot/CSV.hpp>

namespace ctrlcpp::plot{

    void writeCSV(const std::string& path,
                  const std::vector<std::string>& headers,
                  const std::vector<std::vector<double>>& columns) {
        // Get the number of columns and rows
        const std::size_t numColumns = columns.size();
        const std::size_t numRows = columns.empty() ? 0 : columns[0].size();

        // Throw an error if the number of header items don't match the number of data columns.
        if (headers.size() != numColumns) {
            throw std::runtime_error("writeCSV: Number of headers does not match number of columns.");
        }

        std::ofstream file(path);

        // If unable to open the file
        if (!file) {
            throw std::runtime_error("writeCSV: Could not open " + path + " for writing.");
        }

        // Set the decimal place precision to write in the file 
        file << std::setprecision(10);

        // Write the header titles in the file
        for (std::size_t j = 0; j < numColumns; ++j) {
            file << headers[j];
            if (j < (numColumns - 1)) {
                file << ",";
            }
        }
        file << "\n";

        // Write the data in the file, going left to right, up to down.
        for (std::size_t i = 0; i < numRows; ++i) {
            for (std::size_t j = 0; j < numColumns; ++j) {
                file << columns[j][i];
                if (j < (numColumns - 1)) {
                    file << ",";
                }
            }
            file << "\n";
        }
    }

    void writeCSV(const std::string& path,
                  const std::vector<std::string>& headers,
                  const Vector& t,
                  const Matrix& data) {

        // Get the number of columns and rows
        const Index numColumns = 1 + data.cols();
        const Index numRows = data.rows();
                    
        // Throw an error if the number of data rows don't match the number of rows in time column.
        if (t.size() != numRows) {
            throw std::runtime_error("writeCSV: Number of rows in data does not match number of rows in time column.");
        }

        // Throw an error if the number of header items don't match the number of data columns.
        if (headers.size() != static_cast<std::size_t>(numColumns)) {
            throw std::runtime_error("writeCSV: Number of headers does not match number of columns.");
        }

        std::ofstream file(path);

        // If unable to open the file
        if (!file) {
            throw std::runtime_error("writeCSV: Could not open " + path + " for writing.");
        }

        // Set the decimal place precision to write in the file 
        file << std::setprecision(10);

        for(Index j = 0; j < numColumns; ++j) {
            file << headers[static_cast<std::size_t>(j)];
            if (j < (numColumns - 1)) {
                file << ",";
            }
        }
        file << "\n";

        for(Index i = 0; i < numRows; ++i) {
            file << t(i);
            for(Index j = 0; j < (numColumns - 1); ++j) {
                file << "," << data(i, j);
            }
            file << "\n";
        }
    }
}
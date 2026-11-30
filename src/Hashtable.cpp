#include "HashTable.h"
#include "Colors.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cctype>

//constructor for hash table
HashTable::HashTable(size_t cap) : capacity(cap), totalEntries(0), collisionCount(0) 
{
    table.resize(capacity);
}

//makes the id into postion
size_t HashTable::hashFunction(const std::string& key) const 
{
    unsigned long hashValue = 0;
    for (char c : key) 
    {
        hashValue = (hashValue * 31) + static_cast<unsigned char>(c);
    }
    return hashValue % capacity;
}

bool HashTable::insert(const std::string& rawId, const Facility& facility)
{
    std::string normId = rawId;
    std::transform(normId.begin(), normId.end(), normId.begin(), ::toupper);

    size_t index = hashFunction(normId);

    for (const auto& node : table[index]) 
    {
        if (node.key == normId)
        {
            return false; // Duplicate key
        }
    }

    if (!table[index].empty())
    {
        collisionCount++;
    }

    table[index].push_back({normId, facility});
    fileOrderFacilities.push_back(facility);
    totalEntries++;
    return true;
}

bool HashTable::search(const std::string& rawId, Facility& outFacility) const
{
    std::string normId = rawId;
    std::transform(normId.begin(), normId.end(), normId.begin(), ::toupper);

    size_t index = hashFunction(normId);

    for (const auto& node : table[index])
    {
        if (node.key == normId)
        {
            outFacility = node.facility;
            return true;
        }
    }
    return false;
}

//shows every facility in file order with the total
void HashTable::displayAll() const
{
    if (fileOrderFacilities.empty())
    {
        std::cout << ANSI_YELLOW << "No facilities available." << ANSI_RESET << std::endl;
        std::cout << "Total facilities: 0" << std::endl;
        return;
    }
    for (const auto& f : fileOrderFacilities) 
    {
        f.display();
    }
    std::cout << ANSI_GREEN << "Total facilities: " << fileOrderFacilities.size() << ANSI_RESET << std::endl;
}

//trims spaces and lowercases so searches ignore capitalization and outer spaces
static std::string cleanForMatch(const std::string& text)
{
    size_t first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos)
    {
        return "";
    }
    size_t last = text.find_last_not_of(" \t\r\n");
    std::string result = text.substr(first, last - first + 1);
    std::transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

//finds every facility with the exact full name (simple scan, file order)
std::vector<Facility> HashTable::searchByName(const std::string& name) const
{
    std::vector<Facility> matches;
    std::string target = cleanForMatch(name);

    for (const auto& f : fileOrderFacilities)
    {
        if (cleanForMatch(f.getName()) == target)
        {
            matches.push_back(f);
        }
    }
    return matches;
}

//finds every facility in the exact full category (simple scan, file order)
std::vector<Facility> HashTable::searchByCategory(const std::string& category) const
{
    std::vector<Facility> matches;
    std::string target = cleanForMatch(category);

    for (const auto& f : fileOrderFacilities)
    {
        if (cleanForMatch(f.getCategory()) == target)
        {
            matches.push_back(f);
        }
    }
    return matches;
}

//count and percent for each category. categories are grouped ignoring capitalization
//and keep the spelling from the first accepted facility. never divides by zero
void HashTable::displayCategoryReport() const
{
    if (fileOrderFacilities.empty())
    {
        std::cout << ANSI_YELLOW << "No facilities are available." << ANSI_RESET << std::endl;
        std::cout << "Total: 0" << std::endl;
        return;
    }

    std::vector<std::string> categoryNames; //first spelling seen
    std::vector<int> categoryCounts;

    for (const auto& f : fileOrderFacilities)
    {
        std::string key = cleanForMatch(f.getCategory());
        bool found = false;

        for (size_t i = 0; i < categoryNames.size(); i++)
        {
            if (cleanForMatch(categoryNames[i]) == key)
            {
                categoryCounts[i]++;
                found = true;
                break;
            }
        }
        if (!found)
        {
            categoryNames.push_back(f.getCategory());
            categoryCounts.push_back(1);
        }
    }

    //makes the first column wide enough for the longest category
    size_t width = 8;
    for (const auto& c : categoryNames)
    {
        if (c.size() > width)
        {
            width = c.size();
        }
    }

    size_t total = fileOrderFacilities.size();
    std::ios::fmtflags oldFlags = std::cout.flags(); //saved so we can put them back at the end
    std::streamsize oldPrecision = std::cout.precision();
    std::string divider(width + 22, '-');

    std::cout << ANSI_CYAN << std::left << std::setw(width + 2) << "Category"
              << std::right << std::setw(8) << "Count" << std::setw(12) << "Percentage" << ANSI_RESET << std::endl;
    std::cout << ANSI_BLUE << divider << ANSI_RESET << std::endl;

    std::cout << std::fixed << std::setprecision(1);
    for (size_t i = 0; i < categoryNames.size(); i++)
    {
        double percent = 100.0 * categoryCounts[i] / total;
        std::cout << std::left << std::setw(width + 2) << categoryNames[i]
                  << std::right << std::setw(8) << categoryCounts[i]
                  << std::setw(11) << percent << "%" << std::endl;
    }

    std::cout << ANSI_BLUE << divider << ANSI_RESET << std::endl;
    std::cout << ANSI_GREEN << std::left << std::setw(width + 2) << "Total"
              << std::right << std::setw(8) << total << std::setw(11) << 100.0 << "%" << ANSI_RESET << std::endl;

    //puts cout back to normal so later output isn't stuck in fixed format
    std::cout.flags(oldFlags);
    std::cout.precision(oldPrecision);
}

size_t HashTable::getCapacity() const 
{
    return capacity; 
}

size_t HashTable::getEntries() const
{
    return totalEntries; 
}

size_t HashTable::getCollisions() const
{
    return collisionCount;
}


#ifndef DEVICE_H
#define DEVICE_H

#include <string>

class StorageDevice {
public:
    enum class DeviceType {HDD, SSD};
    enum class PartitionTableType {GPT, MBR, NONE};

    StorageDevice(const std::string& manufacturer,
                  const std::string& model,
                  const std::string& serialNumber,
                  DeviceType type,
                  unsigned int capacity,
                  unsigned int partitionCount,
                  unsigned int totalPartitionSize,
                  PartitionTableType tableType);

    std::string getManufacturer() const;
    std::string getModel() const;
    std::string getSerialNumber() const;
    DeviceType getType() const;
    unsigned int getCapacity() const;
    unsigned int getPartitionCount() const;
    unsigned int getTotalPartitionSize() const;
    PartitionTableType getPartitionTableType() const;
    unsigned int getFreeSpace() const;
    bool hasPartitionTable() const;
    
    void setPartitions(unsigned int count, unsigned int totalSize);
    void createPartitionTable(PartitionTableType newType);
    void print();

private:
    std::string m_manufacturer;
    std::string m_model;
    std::string m_serialNumber;
    DeviceType m_type;
    unsigned int m_capacity;
    unsigned int m_partitionCount;
    unsigned int m_totalPartitionSize;
    PartitionTableType m_partitionTableType;
};

#endif
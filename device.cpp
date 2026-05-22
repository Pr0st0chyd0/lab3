#include "device.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>

StorageDevice::StorageDevice(const std::string& manufacturer = "AMD",
                             const std::string& model = "R5 Series",
                             const std::string& serialNumber = "SN6349534",
                             DeviceType type = StorageDevice::DeviceType::SSD,
                             unsigned int capacity = 5120,
                             unsigned int partitionCount = 0,
                             unsigned int totalPartitionSize = 0,
                             PartitionTableType tableType = StorageDevice::PartitionTableType::NONE)
{
    if (manufacturer == "") {
        throw std::invalid_argument("Производитель не может быть задан пустой строкой");
    }
    if (model == "") {
        throw std::invalid_argument("Модель не может быть задана пустой строкой");
    }
    if (serialNumber == "") {
        throw std::invalid_argument("Серийный номер не может быть задан пустой строкой");
    }
    if (capacity == 0) {
        throw std::invalid_argument("Объём должен быть больше 0");
    }
    if (capacity > 32768) {
        throw std::invalid_argument("Объём не должен превышать 32768 GB");
    }
    if (totalPartitionSize > capacity) {
        throw std::invalid_argument("Объём разделов превышает объём накопителя");
    }
    bool countZero = (partitionCount == 0);
    bool sizeZero = (totalPartitionSize == 0);
    if (countZero != sizeZero) {
        throw std::invalid_argument("Количество и суммарный объём разделов должны быть равны 0 одновременно");
    }
    if (partitionCount == 0 && tableType != PartitionTableType::NONE) {
        throw std::invalid_argument("Таблицы разделов существуют, но разделы отсутствуют");
    }
    if (partitionCount > 0 && tableType == PartitionTableType::NONE) {
        throw std::invalid_argument("Разделы существуют, но таблицы разделов отсутствуют");
    }
    m_manufacturer = manufacturer;
    m_model = model;
    m_serialNumber = serialNumber;
    m_type = type;
    m_capacity = capacity;
    m_partitionCount = partitionCount;
    m_totalPartitionSize = totalPartitionSize;
    m_partitionTableType = tableType;
}

std::string StorageDevice::getManufacturer() const { return m_manufacturer; }
std::string StorageDevice::getModel() const { return m_model; }
std::string StorageDevice::getSerialNumber() const { return m_serialNumber; }
StorageDevice::DeviceType StorageDevice::getType() const { return m_type; }
unsigned int StorageDevice::getCapacity() const { return m_capacity; }
unsigned int StorageDevice::getPartitionCount() const { return m_partitionCount; }
unsigned int StorageDevice::getTotalPartitionSize() const { return m_totalPartitionSize; }
StorageDevice::PartitionTableType StorageDevice::getPartitionTableType() const { return m_partitionTableType; }

unsigned int StorageDevice::getFreeSpace() const {
    return m_capacity - m_totalPartitionSize;
}

bool StorageDevice::hasPartitionTable() const {
    return m_partitionTableType != PartitionTableType::NONE;
}

void StorageDevice::setPartitions(unsigned int count, unsigned int totalSize) {
    if (totalSize > m_capacity) {
        throw std::invalid_argument("Объём разделов превышает объём накопителя");
    }
    bool countZero = (count == 0);
    bool sizeZero = (totalSize == 0);
    if (countZero != sizeZero) {
        throw std::invalid_argument("Количество и сумарный объём разделов должны быть равны 0 одновременно");
    }
    if (count == 0 && m_partitionTableType != PartitionTableType::NONE) {
        throw std::invalid_argument("Нельзя установить нулевое количество разделов при существующей таблице разделов");
    }
    if (count > 0 && m_partitionTableType == PartitionTableType::NONE) {
        throw std::invalid_argument("Нельзя установить разделы без таблицы разделов");
    }
    m_partitionCount = count;
    m_totalPartitionSize = totalSize;
}

void StorageDevice::createPartitionTable(PartitionTableType newType) {
    m_partitionTableType = newType;
    m_partitionCount = 0;
    m_totalPartitionSize = 0;
}

void StorageDevice::print() {
    std::cout << m_manufacturer << ", "
              << m_model << ", "
              << m_serialNumber << ", "
              << (m_type == DeviceType::HDD ? "HDD" : "SSD") << ", "
              << m_capacity << " GB" << ", ";
    switch (m_partitionTableType) {
        case PartitionTableType::GPT: std::cout << "GPT" << ", "; break;
        case PartitionTableType::MBR: std::cout << "MBR" << ", "; break;
        default: std::cout << "NONE" << ", ";
    }
    std::cout << (m_partitionTableType!=PartitionTableType::NONE ? "Yes" : "No") << ", "
              << m_partitionCount << ", "
              << m_totalPartitionSize << " GB" << ", "
              << m_capacity - m_totalPartitionSize << " GB\n2";
}

// void printDeviceInfo(const StorageDevice& device) {
//     std::cout << "Производитель: " << device.getManufacturer() << "\n";
//     std::cout << "Модель: " << device.getModel() << "\n";
//     std::cout << "Серийный номер: " << device.getSerialNumber() << "\n";
//     std::cout << "Тип: " << (device.getType() == StorageDevice::DeviceType::HDD ? "HDD" : "SSD") << "\n";
//     std::cout << "Объём: " << device.getCapacity() << " GB\n";
//     std::cout << "Тип таблицы разделов: ";
//     switch (device.getPartitionTableType()) {
//         case StorageDevice::PartitionTableType::GPT: std::cout << "GPT\n"; break;
//         case StorageDevice::PartitionTableType::MBR: std::cout << "MBR\n"; break;
//         default: std::cout << "NONE\n";
//     }
//     std::cout << "Наличие таблицы разделов: " << (device.hasPartitionTable() ? "Yes" : "No") << "\n";
//     std::cout << "Количество разделов: " << device.getPartitionCount() << "\n";
//     std::cout << "Объём разделов: " << device.getTotalPartitionSize() << " GB\n";
//     std::cout << "Свободное место: " << device.getFreeSpace() << " GB\n";
// }

// int main() {
//     setlocale(LC_ALL, "ru_RU.UTF-8");

//     try {
//         std::cout << "Создание объекта по значению\n";
//         StorageDevice hdd("Seagate", "Barracuda", "SN123456",
//                           StorageDevice::DeviceType::HDD, 1024,
//                           2, 512,
//                           StorageDevice::PartitionTableType::GPT);
//         printDeviceInfo(hdd);

//         std::cout << "Создание объекта через ссылку\n";
//         StorageDevice& refHdd = hdd;
//         std::cout << "Изменение разделов через ссылку:\n";
//         refHdd.setPartitions(4, 1024);
//         printDeviceInfo(refHdd);

//         std::cout << "Создание объекта через указатель\n";
//         StorageDevice* ptrSsd = new StorageDevice("Samsung", "EVO 970", "SN789012",
//                                                   StorageDevice::DeviceType::SSD, 512,
//                                                   0, 0,
//                                                   StorageDevice::PartitionTableType::NONE);
//         printDeviceInfo(*ptrSsd);

//         std::cout << "Создание таблицы разделов через указатель:\n";
//         ptrSsd->createPartitionTable(StorageDevice::PartitionTableType::GPT);
//         ptrSsd->setPartitions(2, 256);
//         printDeviceInfo(*ptrSsd);

//         delete ptrSsd;

//     } catch (const std::exception& e) {
//         std::cerr << "Ошибка: " << e.what() << "\n\n";
//     }

//     try {
//         std::cout << "Попытка создать объект с разделами, но без таблицы:\n";
//         StorageDevice hdd("Samsung", "EVO970", "SN789012",
//                           StorageDevice::DeviceType::SSD, 100,
//                           1, 10,
//                           StorageDevice::PartitionTableType::NONE);
//         printDeviceInfo(hdd);
//     } catch (const std::exception& e) {
//         std::cerr << "Ошибка: " << e.what() << "\n\n";
//     }
    
//     try {
//         std::cout << "Попытка создать объект с общим объемом разделов, но без самих разделов:\n";
//         StorageDevice hdd("Samsung", "EVO970", "SN789012",
//                           StorageDevice::DeviceType::SSD, 100,
//                           0, 10,
//                           StorageDevice::PartitionTableType::GPT);
//         printDeviceInfo(hdd);
//     } catch (const std::exception& e) {
//         std::cerr << "Ошибка: " << e.what() << "\n\n";
//     }
    
//     try {
//         std::cout << "Попытка создать объект с объемом разделов > емкости накопителя\n";
//         StorageDevice hdd("Samsung", "EVO970", "SN789012",
//                           StorageDevice::DeviceType::SSD, 100,
//                           2, 200,
//                           StorageDevice::PartitionTableType::MBR);
//         printDeviceInfo(hdd);
//     } catch (const std::exception& e) {
//         std::cerr << "Ошибка: " << e.what() << "\n\n";
//     }
    
//     try {
//         std::cout << "Попытка создать объект с емкостью = 0\n";
//         StorageDevice hdd("Samsung", "EVO970", "SN789012",
//                           StorageDevice::DeviceType::SSD, 0,
//                           2, 200,
//                           StorageDevice::PartitionTableType::MBR);
//         printDeviceInfo(hdd);
//     } catch (const std::exception& e) {
//         std::cerr << "Ошибка: " << e.what() << "\n\n";
//     }
    
//     try {
//         std::cout << "Попытка создать объект с емкостью больше 32768 GB\n";
//         StorageDevice hdd("Samsung", "EVO970", "SN789012",
//                           StorageDevice::DeviceType::SSD, 40000,
//                           2, 200,
//                           StorageDevice::PartitionTableType::MBR);
//         printDeviceInfo(hdd);
//     } catch (const std::exception& e) {
//         std::cerr << "Ошибка: " << e.what() << "\n\n";
//     }
//     return 0;
// }

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");

    try {
        std::cout << "Массив из 5 объектов:\n\n";
        
        StorageDevice devices[5];
        //     StorageDevice(),
        //     StorageDevice("Seagate", "Barracuda", "SN111"),
        //     StorageDevice("Samsung", "EVO 970", "SN222", StorageDevice::DeviceType::SSD),
        //     StorageDevice("WD", "Black", "SN333", StorageDevice::DeviceType::HDD, 4096, 3, 2048, StorageDevice::PartitionTableType::GPT),
        //     StorageDevice("Kingston", "A2000", "SN444", StorageDevice::DeviceType::SSD, 512, 1, 256, StorageDevice::PartitionTableType::MBR)
        // };

        for (int i = 0; i < 5; ++i) devices[i].print();
    
        StorageDevice* ptrDevices = new StorageDevice[3];
        // std::cout << "Адрес указателя на массив: " << &ptrDevices << "\n";
        
        // std::cout << "Вывод массива через указатель:\n";
        // for (int i = 0; i < 5; ++i) {
        //     std::cout << "Объект " << i + 1 << ":\n";
        //     printDeviceInfo(*(ptrDevices + i));
        //     std::cout << "Адрес: " << ptrDevices + i << "\n\n";
        // }
        std::cout << "\n\nВывод массива через указатель:\n\n";
        for (int i = 0; i < 3; ++i) ptrDevices[i].print();

        std::cout << "\n\nМассив из 3-х указателей:\n\n";
        
        StorageDevice* ptrArray[3];

        ptrArray[0] = new StorageDevice();
        ptrArray[1] =new StorageDevice("Toshiba", "P300", "SN666");
        ptrArray[2] =new StorageDevice("Crucial", "MX500", "SN777", StorageDevice::DeviceType::SSD, 1024);

        for (int i = 0; i < 3; ++i) ptrArray[i]->print();

        // std::cout << "\n\nДемонстрация изменения объектов через указатели:\n";
        // std::cout << "Изменение разделов для Toshiba:\n";
        // ptrArray[1]->setPartitions(6, 3072);
        // printDeviceInfo(*ptrArray[1]);
        
        // std::cout << "Создание таблицы разделов для Intel:\n";
        // ptrArray[0]->createPartitionTable(StorageDevice::PartitionTableType::GPT);
        // ptrArray[0]->setPartitions(3, 1024);
        // printDeviceInfo(*ptrArray[0]);

        for (int i = 0; i < 3; ++i) {
            delete ptrArray[i];
        }

    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n\n";
    }

    // try {
    //     std::cout << "\n\nПопытка создать объект с разделами, но без таблицы:\n";
    //     StorageDevice hdd("Samsung", "EVO970", "SN789012",
    //                       StorageDevice::DeviceType::SSD, 100,
    //                       1, 10,
    //                       StorageDevice::PartitionTableType::NONE);
    //     printDeviceInfo(hdd);
    // } catch (const std::exception& e) {
    //     std::cerr << "Ошибка: " << e.what() << "\n\n";
    // }
    
    // try {
    //     std::cout << "Попытка создать объект с общим объемом разделов, но без самих разделов:\n";
    //     StorageDevice hdd("Samsung", "EVO970", "SN789012",
    //                       StorageDevice::DeviceType::SSD, 100,
    //                       0, 10,
    //                       StorageDevice::PartitionTableType::GPT);
    //     printDeviceInfo(hdd);
    // } catch (const std::exception& e) {
    //     std::cerr << "Ошибка: " << e.what() << "\n\n";
    // }
    
    // try {
    //     std::cout << "Попытка создать объект с объемом разделов > емкости накопителя\n";
    //     StorageDevice hdd("Samsung", "EVO970", "SN789012",
    //                       StorageDevice::DeviceType::SSD, 100,
    //                       2, 200,
    //                       StorageDevice::PartitionTableType::MBR);
    //     printDeviceInfo(hdd);
    // } catch (const std::exception& e) {
    //     std::cerr << "Ошибка: " << e.what() << "\n\n";
    // }
    
    // try {
    //     std::cout << "Попытка создать объект с емкостью = 0\n";
    //     StorageDevice hdd("Samsung", "EVO970", "SN789012",
    //                       StorageDevice::DeviceType::SSD, 0,
    //                       2, 200,
    //                       StorageDevice::PartitionTableType::MBR);
    //     printDeviceInfo(hdd);
    // } catch (const std::exception& e) {
    //     std::cerr << "Ошибка: " << e.what() << "\n\n";
    // }
    
    // try {
    //     std::cout << "Попытка создать объект с емкостью больше 32768 GB\n";
    //     StorageDevice hdd("Samsung", "EVO970", "SN789012",
    //                       StorageDevice::DeviceType::SSD, 40000,
    //                       2, 200,
    //                       StorageDevice::PartitionTableType::MBR);
    //     printDeviceInfo(hdd);
    // } catch (const std::exception& e) {
    //     std::cerr << "Ошибка: " << e.what() << "\n\n";
    // }
    return 0;
}
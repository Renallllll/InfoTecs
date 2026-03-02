/**
 * @file serializer.hpp
 * @brief Утилиты сериализации/десериализации через cereal (бинарный формат).
 *
 * Протокол передачи данных по TCP:
 *   [4 байта — длина тела][тело — бинарные данные cereal]
 *
 * encode_length / decode_length — упаковывают длину в 4 байта (big-endian).
 */
#pragma once

#include <sstream>
#include <string>
#include <cstdint>
#include <cereal/archives/binary.hpp>

namespace integral {

    /**
     * @brief Сериализует любой объект в бинарную строку.
     * @tparam T Тип объекта (должен иметь метод serialize для cereal).
     * @param obj Объект для сериализации.
     * @return Строка с бинарными данными.
     */
    template<typename T>
    std::string serialize(const T& obj) {
        std::ostringstream oss(std::ios::binary);
        {
            cereal::BinaryOutputArchive ar(oss);
            ar(obj); // cereal записывает объект в поток
        }
        return oss.str();
    }

    /**
     * @brief Десериализует объект из бинарной строки.
     * @tparam T Тип результирующего объекта.
     * @param data Бинарные данные.
     * @return Восстановленный объект.
     */
    template<typename T>
    T deserialize(const std::string& data) {
        std::istringstream iss(data, std::ios::binary);
        cereal::BinaryInputArchive ar(iss);
        T obj;
        ar(obj); // cereal читает объект из потока
        return obj;
    }

    /**
     * @brief Кодирует 32-битное число в 4 байта (big-endian).
     * @param len Длина, которую нужно закодировать.
     * @return Строка из 4 байт.
     */
    inline std::string encode_length(uint32_t len) {
        char buf[4];
        buf[0] = (len >> 24) & 0xFF; // старший байт
        buf[1] = (len >> 16) & 0xFF;
        buf[2] = (len >> 8) & 0xFF;
        buf[3] = (len) & 0xFF; // младший байт
        return std::string(buf, 4);
    }

    /**
     * @brief Декодирует 4 байта (big-endian) обратно в число.
     * @param buf Указатель на 4 байта.
     * @return Длина сообщения.
     */
    inline uint32_t decode_length(const char* buf) {
        return (static_cast<uint32_t>((unsigned char)buf[0]) << 24) |
            (static_cast<uint32_t>((unsigned char)buf[1]) << 16) |
            (static_cast<uint32_t>((unsigned char)buf[2]) << 8) |
            (static_cast<uint32_t>((unsigned char)buf[3]));
    }

} // namespace integral

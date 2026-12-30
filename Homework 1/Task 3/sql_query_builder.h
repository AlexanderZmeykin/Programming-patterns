#pragma once

#include <string>
#include <vector>
#include <map>
#include <tuple>
#include <sstream>

class SqlSelectQueryBuilder 
{
public:
    SqlSelectQueryBuilder& AddColumn(const std::string& column) 
    {
        columns_.push_back(column);
        return *this;
    }

    SqlSelectQueryBuilder& AddColumns(const std::vector<std::string>& columns) noexcept 
    {
        for (const auto& col : columns) columns_.push_back(col);
        return *this;
    }

    SqlSelectQueryBuilder& AddFrom(const std::string& table) 
    {
        table_ = table;
        return *this;
    }

    SqlSelectQueryBuilder& AddWhere(const std::string& key, const std::string& value) 
    {
        where_.emplace_back(key, "=", value);
        return *this;
    }

    SqlSelectQueryBuilder& AddWhere(const std::map<std::string, std::string>& kv) noexcept 
    {
        for (const auto& [k, v] : kv) where_.emplace_back(k, "=", v);
        return *this;
    }

    virtual std::string BuildQuery() const 
    {
        std::ostringstream query;

        query << "SELECT ";
        if (columns_.empty()) 
        {
            query << "*";
        }
        else 
        {
            for (std::size_t i = 0; i < columns_.size(); ++i) 
            {
                if (i > 0) query << ", ";
                query << columns_[i];
            }
        }

        if (!table_.empty()) query << " FROM " << table_;

        if (!where_.empty()) 
        {
            query << " WHERE ";
            for (std::size_t i = 0; i < where_.size(); ++i) 
            {
                if (i > 0) query << " AND ";
                const auto& [key, op, value] = where_[i];
                query << key << op << value;
            }
        }

        query << ";";
        return query.str();
    }

protected:
    void AddCondition(const std::string& key,
        const std::string& op,
        const std::string& value) 
    {
        where_.emplace_back(key, op, value);
    }

    std::vector<std::string> columns_;
    std::string table_;
    std::vector<std::tuple<std::string, std::string, std::string>> where_;
};
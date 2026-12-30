#pragma once

#include "sql_query_builder.h"

class AdvancedSqlSelectQueryBuilder : public SqlSelectQueryBuilder 
{
public:
    AdvancedSqlSelectQueryBuilder& AddColumn(const std::string& c) 
    {
        SqlSelectQueryBuilder::AddColumn(c);
        return *this;
    }

    AdvancedSqlSelectQueryBuilder& AddColumns(const std::vector<std::string>& cs) noexcept 
    {
        SqlSelectQueryBuilder::AddColumns(cs);
        return *this;
    }

    AdvancedSqlSelectQueryBuilder& AddFrom(const std::string& t) 
    {
        SqlSelectQueryBuilder::AddFrom(t);
        return *this;
    }

    AdvancedSqlSelectQueryBuilder& AddWhere(const std::string& k, const std::string& v) 
    {
        SqlSelectQueryBuilder::AddWhere(k, v);
        return *this;
    }

    AdvancedSqlSelectQueryBuilder& AddWhere(const std::map<std::string, std::string>& kv) noexcept 
    {
        SqlSelectQueryBuilder::AddWhere(kv);
        return *this;
    }

    AdvancedSqlSelectQueryBuilder& AddWhereGreater(const std::string& key,
        const std::string& value) 
    {
        AddCondition(key, ">", value);
        return *this;
    }

    AdvancedSqlSelectQueryBuilder& AddWhereLess(const std::string& key,
        const std::string& value) 
    {
        AddCondition(key, "<", value);
        return *this;
    }
};
#include "advanced_sql_query_builder.h"

#include <cassert>
#include <iostream>

int main() 
{
    {
        AdvancedSqlSelectQueryBuilder qb;
        qb.AddColumns({ "name", "phone" });
        qb.AddFrom("students");
        qb.AddWhereGreater("id", "42");

        const std::string expected =
            "SELECT name, phone FROM students WHERE id>42;";
        assert(qb.BuildQuery() == expected);
        std::cout << qb.BuildQuery() << "\n";
    }

    {
        AdvancedSqlSelectQueryBuilder qb;
        qb.AddColumns({ "name" });
        qb.AddFrom("students");
        qb.AddWhereLess("age", "18");

        const std::string expected =
            "SELECT name FROM students WHERE age<18;";
        assert(qb.BuildQuery() == expected);
        std::cout << qb.BuildQuery() << "\n";
    }

    {
        AdvancedSqlSelectQueryBuilder qb;
        qb.AddColumn("name")
            .AddFrom("students")
            .AddWhere("city", "Moscow")
            .AddWhereGreater("age", "18")
            .AddWhereLess("age", "65");

        const std::string expected =
            "SELECT name FROM students "
            "WHERE city=Moscow AND age>18 AND age<65;";
        assert(qb.BuildQuery() == expected);
        std::cout << qb.BuildQuery() << "\n";
    }

    {
        AdvancedSqlSelectQueryBuilder qb;
        qb.AddFrom("students");
        qb.AddWhere(std::map<std::string, std::string>{{"id", "42"}});
        qb.AddWhereGreater("score", "90");

        const std::string expected =
            "SELECT * FROM students WHERE id=42 AND score>90;";
        assert(qb.BuildQuery() == expected);
        std::cout << qb.BuildQuery() << "\n";
    }

    std::cout << "All tests passed!\n";
    return 0;
}
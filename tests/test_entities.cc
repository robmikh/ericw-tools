#include <gtest/gtest.h>

#include <light/entities.hh>
#include <common/bspfile.hh>

TEST(entities, checkEmptyValues)
{
    entdict_t good1{};
    entdict_t good2{{"foo", "bar"}};
    entdict_t bad1{{"foo", ""}};
    entdict_t bad2{{"", "bar"}};
    entdict_t bad3{{"", ""}};

    EXPECT_TRUE(EntDict_CheckNoEmptyValues(nullptr, good1));
    EXPECT_TRUE(EntDict_CheckNoEmptyValues(nullptr, good2));
    EXPECT_FALSE(EntDict_CheckNoEmptyValues(nullptr, bad1));
    EXPECT_FALSE(EntDict_CheckNoEmptyValues(nullptr, bad2));
    EXPECT_FALSE(EntDict_CheckNoEmptyValues(nullptr, bad3));

    // Half-Life omits empty values when writing the entity lump, so they
    // shouldn't be reported as warnings. Empty keys are still invalid.
    mbsp_t hlbsp{};
    hlbsp.loadversion = &bspver_hl;

    EXPECT_TRUE(EntDict_CheckNoEmptyValues(&hlbsp, good1));
    EXPECT_TRUE(EntDict_CheckNoEmptyValues(&hlbsp, good2));
    EXPECT_TRUE(EntDict_CheckNoEmptyValues(&hlbsp, bad1));
    EXPECT_FALSE(EntDict_CheckNoEmptyValues(&hlbsp, bad2));
    EXPECT_FALSE(EntDict_CheckNoEmptyValues(&hlbsp, bad3));
}

TEST(entdata, writeOmitsEmptyValues)
{
    std::vector<entdict_t> ents{entdict_t{
        {"classname", "worldspawn"},
        {"empty_key", ""},
        {"space_key", " "},
        {"normal_key", "value"},
    }};

    EXPECT_EQ(EntData_Write(ents), R"({
"classname" "worldspawn"
"empty_key" ""
"space_key" " "
"normal_key" "value"
}
)");

    EXPECT_EQ(EntData_Write(ents, true), R"({
"classname" "worldspawn"
"space_key" " "
"normal_key" "value"
}
)");
}

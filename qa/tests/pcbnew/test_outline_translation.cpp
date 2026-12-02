/*
 * This program source code file is part of KiCad, a free EDA CAD application.
 * Copyright The KiCad Developers, see AUTHORS.txt for contributors.
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <qa_utils/wx_utils/unit_test_utils.h>

#include <board.h>
#include <convert_shape_list_to_polygon.h>
#include <geometry/shape_poly_set.h>
#include <pcb_shape.h>

#include <array>
#include <memory>
#include <set>
#include <vector>


BOOST_AUTO_TEST_CASE( OutlineIntersectionOwnersAreTranslationInvariant )
{
    // All four endpoints have the same norm at the origin. A norm-based map
    // therefore aliases distinct edges, including the two actual crossing edges.
    const std::array<VECTOR2I, 4> vertices = {
        VECTOR2I( -20000000, -10000000 ), VECTOR2I( 20000000, 10000000 ),
        VECTOR2I( -20000000, 10000000 ), VECTOR2I( 20000000, -10000000 )
    };

    for( const VECTOR2I& offset : { VECTOR2I( 0, 0 ), VECTOR2I( 53500000, 241400000 ),
                                    VECTOR2I( -100000000, -250000000 ) } )
    {
        BOARD board;
        std::vector<std::unique_ptr<PCB_SHAPE>> owned;
        std::vector<PCB_SHAPE*> shapes;

        for( size_t i = 0; i < vertices.size(); ++i )
        {
            auto shape = std::make_unique<PCB_SHAPE>( &board, SHAPE_T::SEGMENT );
            shape->SetStart( vertices[i] + offset );
            shape->SetEnd( vertices[( i + 1 ) % vertices.size()] + offset );
            shape->SetLayer( Edge_Cuts );
            shapes.push_back( shape.get() );
            owned.push_back( std::move( shape ) );
        }

        const std::set<BOARD_ITEM*> expected = { shapes[0], shapes[2] };
        size_t errors = 0;
        OUTLINE_ERROR_HANDLER handler =
                [&]( const wxString&, BOARD_ITEM* aItemA, BOARD_ITEM* aItemB, const VECTOR2I& )
                {
                    ++errors;
                    const std::set<BOARD_ITEM*> actual = { aItemA, aItemB };
                    BOOST_CHECK( actual == expected );
                };

        SHAPE_POLY_SET polygons;
        BOOST_CHECK( !ConvertOutlineToPolygon( shapes, polygons, 1000, 100, true, &handler ) );
        BOOST_CHECK_EQUAL( errors, 1u );
    }
}

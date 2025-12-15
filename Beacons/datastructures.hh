// Datastructures.hh
/*COMP.CS.300 Data Structures and algorithms 1
Harjoitustyö: Beacons of RGB
Name / nimi : Eino Sundquist
Student number / opiskelijanumero: 151934685
Username / käyttäjätunnus: eino_sundquist
E-Mail: eino.sundquist@tuni.fi
Palautteen kieli (fi/en): fi
*/


#ifndef DATASTRUCTURES_HH
#define DATASTRUCTURES_HH

#include <string>
#include <vector>
#include <unordered_map>
#include <utility>
#include <limits>
#include <source_location>


// Type for beacon IDs
using BeaconID = std::string;
using Name = std::string;

// Return value for cases where required beacon was not found
BeaconID const NO_BEACON= "--NO_BEACON--";

// Return value for cases where integer values were not found
int const NO_VALUE = std::numeric_limits<int>::min();

// Return value for cases where name values were not found
Name const NO_NAME = "-- NO_NAME --";

// Type for a coordinate (x, y)
struct Coord
{
    int x = NO_VALUE;
    int y = NO_VALUE;
};

// Example: Defining == and hash function for Coord so that it can be used
// as key for std::unordered_map/set, if needed
inline bool operator==(Coord c1, Coord c2) { return c1.x == c2.x && c1.y == c2.y; }
inline bool operator!=(Coord c1, Coord c2) { return !(c1==c2); } // Not strictly necessary

struct CoordHash
{
    std::size_t operator()(Coord xy) const
    {
        auto hasher = std::hash<int>();
        auto xhash = hasher(xy.x);
        auto yhash = hasher(xy.y);
        // Combine hash values (magic!)
        return xhash ^ (yhash + 0x9e3779b9 + (xhash << 6) + (xhash >> 2));
    }
};

// Example: Defining < for Coord so that it can be used
// as key for std::map/set
inline bool operator<(Coord c1, Coord c2)
{
    if (c1.y < c2.y) { return true; }
    else if (c2.y < c1.y) { return false; }
    else { return c1.x < c2.x; }
}

// Return value for cases where coordinates were not found
Coord const NO_COORD = {NO_VALUE, NO_VALUE};

// Type for color (RGB)
struct Color
{
    int r = NO_VALUE;
    int g = NO_VALUE;
    int b = NO_VALUE;
};

// Equality and non-equality comparisons for Colors
inline bool operator==(Color c1, Color c2) { return c1.r == c2.r && c1.g == c2.g && c1.b == c2.b; }
inline bool operator!=(Color c1, Color c2) { return !(c1==c2); }

// Return value for cases where color was not found
Color const NO_COLOR = {NO_VALUE, NO_VALUE, NO_VALUE};

// Type for light transmission cost (used only in the second assignment)
using Cost = int;

// Return value for cases where cost is unknown
Cost const NO_COST = NO_VALUE;

// This exception class is there just so that the user interface can notify
// about operations which are not (yet) implemented
class NotImplemented : public std::exception
{
public:
    explicit NotImplemented(std::string const msg = "",
                            const std::source_location location = std::source_location::current())
        : msg_{}
    {
        std::string funcname = location.function_name();
        if (auto namestart = funcname.find_last_of(':'); namestart != std::string::npos)
        { funcname.erase(0, namestart+1); }
        if (auto nameend = funcname.find_first_of('('); nameend != std::string::npos)
        { funcname.erase(nameend, std::string::npos); }
        msg_ = (!msg.empty() ? msg+" in " : "")+funcname+"()";
    }
    virtual const char* what() const noexcept override
    {
        return msg_.c_str();
    }
private:
    std::string msg_;
};

// This is the class you are supposed to implement

class Datastructures
{
public:
    Datastructures();
    ~Datastructures();

    // A operations

    // Estimate of performance: O(1)
    // Short rationale for estimate: since beacons_ is unordered_map, finding id is on average O(1). Inserting the beacon
    //is also O(1).
    bool add_beacon(BeaconID id, Name const& name, Coord xy, Color color);

    // Estimate of performance: O(1)
    // Short rationale for estimate: unorder_map.size() complexity is constant.
    int beacon_count();

    // Estimate of performance: O(n)
    // Short rationale for estimate: unordered_map.clear() complexity is linear.
    void clear_beacons();

    // Estimate of performance:O(n)
    // Short rationale for estimate: goes through all beacons_ ids (n) and adds them to the vector.
    // Adding to the vector is O(1)
    std::vector<BeaconID> all_beacons();

    // Estimate of performance: O(1)
    // Short rationale for estimate: unordered_map.find() is on average O(1).
    Name get_name(BeaconID id);

    // Estimate of performance: O(1)
    // Short rationale for estimate: unordered_map.find() is on average O(1).
    Coord get_coordinates(BeaconID id);

    // Estimate of performance: O(1)
    // Short rationale for estimate: unordered_map.find() is on average O(1).
    Color get_color(BeaconID id);

    // We recommend you implement the operations below only after implementing the ones above

    // Estimate of performance:O(nlog(n))
    // Short rationale for estimate: Uses all_beacons which is O(n). After that uses sort algorithm
    //that has complexity of O(nlog(n))
    std::vector<BeaconID> beacons_alphabetically();

    // Estimate of performance: O(nlog(n))
    // Short rationale for estimate:Uses all_beacons which is O(n). After that uses sort algorithm
    //that has complexity of O(nlog(n))
    std::vector<BeaconID> beacons_brightness_increasing();

    // Estimate of performance:O(n)
    // Short rationale for estimate: uses algorithm min_element which is O(n)
    BeaconID min_brightness();

    // Estimate of performance:O(n)
    // Short rationale for estimate: uses algorithm max_element which is O(n)
    BeaconID max_brightness();

    // Estimate of performance: O(nlog(n))
    // Short rationale for estimate: First goes through all n in beacons_ and
    //lastly uses sort which is O(nlog(n))
    std::vector<BeaconID> find_beacons(Name const& name);

    // Estimate of performance:O(1)
    // Short rationale for estimate: algorithm find in unorder_map is on average O(1).
    // operator[] is also on average O(1)
    bool change_beacon_name(BeaconID id, Name const& newname);

    // We recommend you implement the operations below only after implementing the ones above

    // Estimate of performance:O(1)
    // Short rationale for estimate:all the steps are O(1) (e.g unorderd_map.find())
    bool add_lightbeam(BeaconID sourceid, BeaconID targetid);

    // Estimate of performance:O(nlog(n))
    // Short rationale for estimate:sort algorithm is O(nlog(n))
    std::vector<BeaconID> get_lightsources(BeaconID id);

    // Estimate of performance:O(n)
    // Short rationale for estimate: Goes through all the beacons in the path. Unordered_map.find() is constant on average.
    std::vector<BeaconID> path_outbeam(BeaconID id);

    // B operations

    // Estimate of performance:O(n)
    // Short rationale for estimate:if all beacons are connected and the given beacon is the last on this "queue",
    //it goes through all the beacons in beacons_.
    //other methods are constant.
    std::vector<BeaconID> path_inbeam_longest(BeaconID id);

    // Estimate of performance:O(n)
    // Short rationale for estimate:Every beacon in beacons_ might have to be checked
    //because recursion is used to calculate the source beacons color as well so if the given beacon is last on
    // this connected "queue", all beacons color have to be calculated.
    //
    Color total_color(BeaconID id);

    // Estimate of performance:O(n)
    // Short rationale for estimate: If xpoint1 is in the fibres_ already, goes through all it's neighbours (n). All the other methdos
    //used are O(1).
    bool add_fibre(Coord xpoint1, Coord xpoint2, Cost cost);

    // Estimate of performance:O(n)
    // Short rationale for estimate: std::sort is nlog(n)
    std::vector<Coord> all_xpoints();

    // Estimate of performance:O(nlog(n)
    // Short rationale for estimate:Goes through all neighbours and uses sort which is O(nlog(n))
    std::vector<std::pair<Coord, Cost>> get_fibres_from(Coord xpoint);

    // Estimate of performance:O(nlog(n)
    // Short rationale for estimate: Goes throug all nodes (n),the complexity of sort is nlog(n) and
    //eraseing duplicates is O(n)
    std::vector<std::pair<Coord, Coord>> all_fibres();

    // Estimate of performance:O(n)
    // Short rationale for estimate:Goes through all neighbours for both nodes with remove_if
    bool remove_fibre(Coord xpoint1, Coord xpoint2);

    // Estimate of performance:O(n)
    // Short rationale for estimate: clear() complexity is O(n)
    void clear_fibres();

    // We recommend you implement the operations below only after implementing the ones above

    // Estimate of performance:O(n+k)
    // Short rationale for estimate:At worst goes through every node (n) and every fibre (k) but it
    //can find the destination quicker. This is why it's actually more efficent than BFS for finding any route.
    std::vector<std::pair<Coord, Cost>> route_any(Coord fromxpoint, Coord toxpoint);

    // C operations

    // Estimate of performance:O(n+k)
    // Short rationale for estimate: Goes through every node (n) and every fibre (k).
    std::vector<std::pair<Coord, Cost>> route_least_xpoints(Coord fromxpoint, Coord toxpoint);

    // Estimate of performance:O((n+k)log(n))
    // Short rationale for estimate:Goes through all nodes and fibres. priority_queue methods are log(n)
    std::vector<std::pair<Coord, Cost>> route_fastest(Coord fromxpoint, Coord toxpoint);

    // Estimate of performance:
    // Short rationale for estimate:
    std::vector<Coord> route_fibre_cycle(Coord startxpoint);

private:
    // Explain below your rationale for choosing the data structures you use in this class.

    // Add stuff needed for your class implementation below


    //Struct Beacon where all the relevant information gets stored. When all the information related to a single beacon is in
    //a single struct, it makes it easy to get the wanted information.
    struct Beacon{

        BeaconID id;
        Name name;
        Coord coord;
        Color color;

        //Function to calculate the brightness of the beacon
        int brightness() const{
            return (3 * color.r + 6 * color.g + color.b);
        }

        //the beacon that this beacon emits light to
        BeaconID target_beacon;

        //vector with beacon ids that emit light to this beacon
        std::vector<BeaconID> source_beacons;
    };

    //Unordered_map for all the beacons. Since Id can only be with one beacon, it's map's key. Also cause ids are not
    //in any spesific order, unordered_map is best.
    std::unordered_map<BeaconID, Beacon> beacons_;

    enum NodeColor{
        WHITE,
        GRAY,
        BLACK,
    };

    //struct for a node in the fibres_ graph. Node has a coord and a vector with pointers to it's neighbour nodes and
    //the cost of the fibre between the two nodes. Like this it will be easier to get the most cost efficent
    //path with fibres between two given nodes.
    struct FibreNode{

        Coord coord;

        std::vector<std::pair<FibreNode*, Cost>> neighbours;

        NodeColor nodecolor = WHITE;

        Cost distance = std::numeric_limits<Cost>::max();;

        FibreNode* previous = nullptr;

    };


    //Unordered_map for all the fibres. Coord that the fibre starts from is the key and the paiload is
    //FibreNode
    std::unordered_map<Coord,FibreNode, CoordHash> fibres_;

    //relax function to calculate if the distance to tonode is
    //cheaper than the cost before. Returns true if the cost is
    //cheaper
    bool relax(FibreNode* fromnode, FibreNode* tonode, Cost cost);

};

#endif // DATASTRUCTURES_HH

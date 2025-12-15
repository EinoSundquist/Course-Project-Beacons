// Datastructures.cc

#include "datastructures.hh"

#include <random>
#include <algorithm>
#include <stack>
#include <queue>
#include <cmath>

// TESTIPALAUTUS

std::minstd_rand rand_engine; // Reasonably quick pseudo-random generator

template <typename Type>
Type random_in_range(Type start, Type end)
{
    auto range = end-start;
    ++range;

    auto num = std::uniform_int_distribution<unsigned long int>(0, range-1)(rand_engine);

    return static_cast<Type>(start+num);
}

// Modify the code below to implement the functionality of the class.
// Also remove comments from the parameter names when you implement
// an operation (Commenting out parameter name prevents compiler from
// warning about unused parameters on operations you haven't yet implemented.)

Datastructures::Datastructures()
{
    // Write any initialization you need here

}

Datastructures::~Datastructures()
{
    // Write any cleanup you need here

}

bool Datastructures::add_beacon(BeaconID id, const Name& name, Coord xy, Color color)
{

    auto it = beacons_.find(id);

    if (it != beacons_.end()){
        return false;

    }else{
        //If id is not found, make a new Beacon and add it to the map beacons_ with id as key.
        //Also return true.
        beacons_.insert({id, Beacon{id, name, xy, color, NO_BEACON, {} }});
        return true;
    }
}

int Datastructures::beacon_count()
{
    return beacons_.size();
}

void Datastructures::clear_beacons()
{
    beacons_.clear();
}

std::vector<BeaconID> Datastructures::all_beacons()
{
    std::vector<BeaconID> ids;

    ids.reserve(beacons_.size());

    //Go through beacons_ and add id to the vector
    for (const auto& [id, beacon] : beacons_){
        ids.push_back(id);
    }

    return ids;
}

Name Datastructures::get_name(BeaconID id)
{

    auto it = beacons_.find(id);

    if (it == beacons_.end()){

        return NO_NAME;

    }else {

        return it->second.name;
    }
}

Coord Datastructures::get_coordinates(BeaconID id)
{

    auto it = beacons_.find(id);

    if (it == beacons_.end()){

        return NO_COORD;

    }else {

        return it->second.coord;
    }
}

Color Datastructures::get_color(BeaconID id)
{

    auto it = beacons_.find(id);

    if (it == beacons_.end()){

        return NO_COLOR;

    }else {

        return it->second.color;
    }
}

std::vector<BeaconID> Datastructures::beacons_alphabetically()
{
    std::vector<BeaconID> names;


    names = all_beacons();

    //Sort this vector alphabetically
    std::sort(names.begin(), names.end(),
              [&](BeaconID& a, BeaconID& b){
                return beacons_.at(a).name <  beacons_.at(b).name; });

    return names;
}

std::vector<BeaconID> Datastructures::beacons_brightness_increasing()
{
    std::vector<BeaconID> colors;

    colors = all_beacons();

    std::sort(colors.begin(), colors.end(),
              [&](const BeaconID& a, const BeaconID& b){
                return beacons_.at(a).brightness() <  beacons_.at(b).brightness(); });

    return colors;
}

BeaconID Datastructures::min_brightness()
{

    if (beacons_.empty()){
        return NO_BEACON;
    }

    auto min = std::min_element(beacons_.begin(), beacons_.end(),
                                   [](auto const& a, auto const& b){
                                    return a.second.brightness() < b.second.brightness(); });

    return min->first;
}

BeaconID Datastructures::max_brightness()
{

    if (beacons_.empty()){
        return NO_BEACON;
    }
    //find max brightness
    auto max = std::max_element(beacons_.begin(), beacons_.end(),
                                   [](auto const& a, auto const& b){
                                       return a.second.brightness() < b.second.brightness(); });

    return max->first;
}

std::vector<BeaconID> Datastructures::find_beacons(Name const& name)
{
    std::vector<BeaconID> names;

    //go through beacons_ and find all ids with the given name
    for (auto &[id, beacon] : beacons_){
        if (beacon.name == name){
            names.push_back(id);
        }
    }
    //sort the vector
    std::sort(names.begin(), names.end());

    return names;
}

bool Datastructures::change_beacon_name(BeaconID id, const Name& newname)
{

    auto it = beacons_.find(id);

    if (it == beacons_.end()){
        return false;

    } else {
        it->second.name = newname;
        return true;
    }

}

bool Datastructures::add_lightbeam(BeaconID sourceid, BeaconID targetid)
{

    auto it1 = beacons_.find(sourceid);
    auto it2 = beacons_.find(targetid);


    if(it1 == beacons_.end() || it2 == beacons_.end() ){
        return false;
    }

    //if source beacon already emits light, return false
    if(it1->second.target_beacon != NO_BEACON){
        return false;
    }

    //make source beacon to emit light to target and add source beacon to targets
    //vector beams_from
    it1->second.target_beacon = targetid;
    it2->second.source_beacons.push_back(sourceid);

    return true;
}

std::vector<BeaconID> Datastructures::get_lightsources(BeaconID id)
{
    std::vector<BeaconID> ids;


    auto it = beacons_.find(id);

    if(it == beacons_.end()){

        ids.push_back(NO_BEACON);
        return ids;
    }
    //if source_beacons is not empty sort it
    ids = it->second.source_beacons;

    std::sort(ids.begin(),ids.end());


    return ids;
}

std::vector<BeaconID> Datastructures::path_outbeam(BeaconID id)
{
    std::vector<BeaconID> path_beams;


    auto it = beacons_.find(id);


    if (it == beacons_.end()){

        path_beams.push_back(NO_BEACON);
        return path_beams;
    }

    //go through the beacons_ until given id doesn't emit light anymore
    while (it != beacons_.end()){
        path_beams.push_back(it->second.id);

        //if beams doesn't emit light, break
        if(it->second.target_beacon == NO_BEACON){
            break;
        }
        //set iterator to point to the next beacon
        it = beacons_.find(it->second.target_beacon);
    }

    return path_beams;
}

std::vector<BeaconID> Datastructures::path_inbeam_longest(BeaconID id)
{
    std::vector<BeaconID> longest_path;

    auto it = beacons_.find(id);


    if (it == beacons_.end()){

        longest_path.push_back(NO_BEACON);
        return longest_path;
    }

    //go through all beacons that emit light to this beacon
    for (auto& source : it->second.source_beacons){

        //Use recursion for the source beacon
        auto source_path = path_inbeam_longest(source);

        //if the source path is longer than the longest, make longest the source path.
        if ( source_path.size() > longest_path.size()){

            //ChatGPT told that moving all of the source_path's content to longest_path is most
            //efficent with the std::move method since it's O(1).
            longest_path = std::move(source_path);
        }
    }
    //add the current id to the vector
    longest_path.push_back(id);
    return longest_path;
}

Color Datastructures::total_color(BeaconID id)
{

    auto it = beacons_.find(id);


    if (it == beacons_.end()){
        return NO_COLOR;
    }

    Color mean_color;

    //if beacons doesn't get any light from other beacons,
    //return it's color
    if (it->second.source_beacons.empty()){
        return it->second.color;
    }

    //give each color element the beacon's color
    int r = it->second.color.r;
    int g = it->second.color.g;
    int b = it->second.color.b;

    //go through all source beacons and calculate the total color
    for (auto& source : it->second.source_beacons){

        //use recursion for the source beacon to get it's mean color.
        Color source_color = total_color(source);

        r += source_color.r;
        g += source_color.g;
        b += source_color.b;
    }

    //calculate the means of every color component
    r = r/(it->second.source_beacons.size() + 1);
    g = g/(it->second.source_beacons.size() + 1);
    b = b/(it->second.source_beacons.size() + 1);

    mean_color = {r,g,b};

    return mean_color;
}

bool Datastructures::add_fibre(Coord xpoint1, Coord xpoint2, Cost cost)
{
    if (xpoint1 == xpoint2){

        return false;
    }

    auto it1 = fibres_.find(xpoint1);
    auto it2 = fibres_.find(xpoint2);

    //check if xpoint1 is on the fibres_. If it is, go through all it's neighbour and check
    //if it is the xpoint2.
    if(it1 != fibres_.end()){

        //go through all the neighbour nodes
        for (auto node : it1->second.neighbours){

            //if the neighbour's coord is xpoint2, return false
            if (node.first->coord == xpoint2){
                return false;
            }
        }

    } else {

        //add the xpoint1 to the fibres_
        fibres_[xpoint1] = FibreNode{xpoint1, {}};
    }

    //if xpoint2 is not in fibres_, add it
    if(it2 == fibres_.end()){

        fibres_[xpoint2] = FibreNode{xpoint2, {}};
    }

    //make pointers to both nodes
    FibreNode* pointer1 = &fibres_[xpoint1];
    FibreNode* pointer2 = &fibres_[xpoint2];

    //add both nodes and cost to each other's neighbour vectors
    pointer1->neighbours.push_back({pointer2, cost});
    pointer2->neighbours.push_back({pointer1, cost});

    return true;
}

std::vector<Coord> Datastructures::all_xpoints()
{
    std::vector<Coord> coords;

    //get all the coords from fibres_
    for (auto& pair : fibres_){

        coords.push_back(pair.first);
    }

    //sort the vector
    std::sort(coords.begin(), coords.end());

    return coords;

}

std::vector<std::pair<Coord, Cost> > Datastructures::get_fibres_from(Coord xpoint)
{

    std::vector<std::pair<Coord, Cost>> x_fibres;

    auto it = fibres_.find(xpoint);

    if (it == fibres_.end()){

        return x_fibres;
    }

    for (const auto& pair : it->second.neighbours){

        //add the pair to the vector
        x_fibres.push_back({pair.first->coord, pair.second});
    }

    //sort the vector by comparing the coords
    std::sort(x_fibres.begin(), x_fibres.end(),
              [] (std::pair<Coord, Cost>& a, std::pair<Coord, Cost>& b) {
        return a.first < b.first; });

    return x_fibres;
}

std::vector<std::pair<Coord, Coord> > Datastructures::all_fibres()
{
    std::vector<std::pair<Coord, Coord>> coords;

    for (auto &node : fibres_){

        for (auto &neighbour: node.second.neighbours){

            Coord coord1 = node.first;
            Coord coord2 = neighbour.first->coord;


            //check that coord2 coord1 is smaller than coord2
            if(coord2 < coord1){

                coords.push_back({coord2, coord1});

            }else{
                coords.push_back({coord1, coord2});
            }
        }
    }

    std::sort(coords.begin(), coords.end(),
              [](auto& a, auto& b){
            if (a.first == b.first) return a.second < b.second;
            return a.first < b.first;});

    //remove duplicates from vector
    auto last = std::unique(coords.begin(), coords.end());

    coords.erase(last, coords.end());

    return coords;
}

bool Datastructures::remove_fibre(Coord xpoint1, Coord xpoint2)
{
    auto it1 = fibres_.find(xpoint1);
    auto it2 = fibres_.find(xpoint2);

    if (it1 == fibres_.end() || it2 == fibres_.end()){
        return false;
    }

    //chatGPT helped with checking and erasing the given fibre from both nodes neighbours
    //using erase with remove_if and tracking it with bool removed

    bool removed = false;

    auto neighbours1_before = it1->second.neighbours;

    //try to find the fibre between the two points and erase it if found
    it1->second.neighbours.erase(std::remove_if(it1->second.neighbours.begin(),
                                it1->second.neighbours.end(),
                                [&] (auto &n){ return n.first == &it2->second;}),
                                it1->second.neighbours.end());

    if (it1->second.neighbours.size() != neighbours1_before.size()){
        removed = true;
    }

    //do the same for xpoint2's node
    auto neighbours2_before = it2->second.neighbours;

    it2->second.neighbours.erase(std::remove_if(it2->second.neighbours.begin(),
                                it2->second.neighbours.end(),
                                [&] (auto &n){ return n.first == &it1->second;}),
                                it2->second.neighbours.end());

    if (it2->second.neighbours.size() != neighbours2_before.size()){
        removed = true;
    }

    return removed;
}

void Datastructures::clear_fibres()
{
    fibres_.clear();
}

std::vector<std::pair<Coord, Cost> > Datastructures::route_any(Coord fromxpoint, Coord toxpoint)
{

    std::vector<std::pair<Coord, Cost>> path;


    if (fibres_.find(fromxpoint) == fibres_.end() || fibres_.find(toxpoint) == fibres_.end()){

        return path;
    }

    //reset all nodes values
    for (auto& node : fibres_) {
        node.second.nodecolor = WHITE;
        node.second.distance = std::numeric_limits<Cost>::max();;
        node.second.previous = nullptr;
    }

    std::stack<FibreNode*> stack;

    FibreNode* start = &fibres_.at(fromxpoint);
    start->nodecolor = GRAY;
    start->distance = 0;

    stack.push(start);

    //DFS search
    while (!stack.empty()){

        FibreNode* current = stack.top();

        stack.pop();

        if (current->coord == toxpoint){
            break;
        }

        if (current->nodecolor == BLACK){
            continue;
        }

        //go through all neighbours
        for (auto next : current->neighbours){

            if (next.first->nodecolor == WHITE){

                next.first->nodecolor = GRAY;

                next.first->distance = current->distance + next.second;

                next.first->previous = current;

                stack.push(next.first);
            }
        }
        //mark current as BLACK (finished)
        current->nodecolor = BLACK;
    }

    //if path was not found, return empty vector
    if (fibres_[toxpoint].distance == std::numeric_limits<Cost>::max()){
        return path;
    }

    FibreNode* node = &fibres_[toxpoint];

    //put all coords and distances to the vector
    while (node != nullptr){

        path.push_back({node->coord, node->distance});
        node= node->previous;
    }

    //reverse the vector so it begins from the fromxoint
    std::reverse(path.begin(), path.end());

    return path;
}

std::vector<std::pair<Coord, Cost>> Datastructures::route_least_xpoints(Coord fromxpoint, Coord toxpoint)
{

    std::vector<std::pair<Coord, Cost>> path;


    if (fibres_.find(fromxpoint) == fibres_.end() || fibres_.find(toxpoint) == fibres_.end()){

        return path;
    }

    //reset all nodes values
    for (auto& node : fibres_) {
        node.second.nodecolor = WHITE;
        node.second.distance = std::numeric_limits<Cost>::max();;
        node.second.previous = nullptr;
    }

    std::queue<FibreNode*> q;

    FibreNode* start = &fibres_.at(fromxpoint);
    start->nodecolor = GRAY;
    start->distance = 0;

    q.push(start);

    //BFS search
    while (!q.empty()){

        FibreNode* current = q.front();

        q.pop();

        if (current->coord == toxpoint){
            break;
        }

        if (current->nodecolor == BLACK){
            continue;
        }

        //go through all neighbours
        for (auto next : current->neighbours){

            if (next.first->nodecolor == WHITE){

                next.first->nodecolor = GRAY;

                next.first->distance = current->distance + next.second;

                next.first->previous = current;

                q.push(next.first);
            }
        }
        //mark current as BLACK (finished)
        current->nodecolor = BLACK;
    }

    //if path was not found, return empty vector
    if (fibres_[toxpoint].distance == std::numeric_limits<Cost>::max()){
        return path;
    }

    FibreNode* node = &fibres_[toxpoint];

    //put all coords and distances to the vector
    while (node != nullptr){

        path.push_back({node->coord, node->distance});
        node= node->previous;
    }

    //reverse the vector so it begins from the fromxoint
    std::reverse(path.begin(), path.end());

    return path;
}

std::vector<std::pair<Coord, Cost>> Datastructures::route_fastest(Coord fromxpoint, Coord toxpoint)
{
    std::vector<std::pair<Coord, Cost>> path;

    if (fibres_.find(fromxpoint) == fibres_.end() || fibres_.find(toxpoint) == fibres_.end()){

        return path;
    }

    //reset all nodes values
    for (auto& node : fibres_) {
        node.second.nodecolor = WHITE;
        node.second.distance = std::numeric_limits<Cost>::max();;
        node.second.previous = nullptr;
    }

    std::priority_queue<std::pair<int,FibreNode*>> pq;

    FibreNode* start = &fibres_.at(fromxpoint);
    start->nodecolor = GRAY;
    start->distance = 0;


    pq.push({start->distance, start});

    //Dijkstra search
    while (!pq.empty()){

        FibreNode* current = pq.top().second;

        pq.pop();

        if (current->coord == toxpoint){
            break;
        }

        if (current->nodecolor == BLACK){
            continue;
        }

        //go through all neighbours
        for (auto &next : current->neighbours){

            if(relax(current, next.first,next.second)){
                pq.push({-next.first->distance, next.first});
            }

            if (next.first->nodecolor == WHITE){
                next.first->nodecolor = GRAY;
            }

        }
        //mark current as BLACK (finished)
        current->nodecolor = BLACK;
    }

    //if path was not found, return empty vector
    if (fibres_[toxpoint].distance == std::numeric_limits<Cost>::max()){
        return path;
    }

    FibreNode* node = &fibres_[toxpoint];

    //put all coords and distances to the vector
    while (node != nullptr){

        path.push_back({node->coord, node->distance});
        node= node->previous;
    }

    //reverse the vector so it begins from the fromxoint
    std::reverse(path.begin(), path.end());

    return path;
}

std::vector<Coord> Datastructures::route_fibre_cycle(Coord startxpoint)
{

    if (fibres_.find(startxpoint) == fibres_.end()){
        return {};
    }

    //reset all nodes values
    for (auto& node : fibres_) {
        node.second.nodecolor = WHITE;
        node.second.previous = nullptr;
    }

    std::stack<FibreNode*> stack;
    FibreNode* start = &fibres_[startxpoint];

    stack.push(start);

    //DFS search
    while (!stack.empty()){

        FibreNode* current = stack.top();

        stack.pop();

        if (current->nodecolor == BLACK)
            continue;

        current->nodecolor = GRAY;

        //go through all neighbours
        for (auto& next : current->neighbours){

            if (next.first->nodecolor == WHITE){

                next.first->nodecolor = GRAY;

                next.first->previous = current;

                stack.push(next.first);

            }else if (next.first->nodecolor == GRAY && next.first != current->previous){

                FibreNode* tmp = current;
                std::vector<Coord> path;

                while (tmp != nullptr && tmp != next.first){
                    path.push_back(tmp->coord);
                    tmp = tmp->previous;
                }
                path.push_back(next.first->coord);

                //reverse the vector so it begins from the fromxoint
                std::reverse(path.begin(), path.end());

                return path;
            }
        }
        current->nodecolor = BLACK;
    }
    return {};
}


bool Datastructures::relax(FibreNode* fromnode, FibreNode* tonode, Cost cost){


    if(tonode->distance > fromnode->distance + cost){

        tonode->distance = fromnode->distance + cost;

        tonode->previous = fromnode;

        return true;
    }
    return false;
}



# Course-Project-Beacons

For this project I was given the base code which had the implementation of the ui and some data types. My job was to implement the functions of the public interface of the Datastructures class as well as datastructures and other methods for the private section of the class.

The user can input beacons. Each beacon has different attributes such as ID, Coord, Color and Cost. All the beacons can be sorted in different ways (alphabetically and comparing brighness). Brigness is calculated using the color of the beacons light. Lightbeams can be added between beacons and a list containing a path of a lightbeam can be returned. The total color of the beacon can also be calculated which is the mean of all the lightbeams coming to the beacon and the outgoing light of the beacon itself.

Fibres can also be added to the coordinate system and each fibre has a cost. These fibres can form a big network that also connects to different beacons. There are functions that calculate the path from given beacon to different beacons in a few different ways: Any path found, the path with the least fibres and the fastest route. The fastest route meaning the route there the overall cost of the path is smallest.

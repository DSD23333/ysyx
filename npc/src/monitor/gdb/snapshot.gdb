define load-snap
    dont-repeat

    if $argc == 0
        maintenance packet qusr:ltmp
    else
        maintenance packet qusr:l$arg0
    end

    maintenance flush register-cache
    dashboard
end

document load-snap
Load an NPC snapshot.

Usage:
  load-snap          Load ltmp
  load-snap <name>   Load specified snapshot
end


define save-snap
    dont-repeat

    if $argc == 0
        maintenance packet qusr:stmp
    else
        maintenance packet qusr:s$arg0
    end

end

document save-snap
Svae an NPC snapshot.

Usage:
  save-snap          Save to tmp
  save-snap <name>   Save specified snapshot
end

local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.Camera.X0 = -1000
MapInfo.Camera.Z0 = -1000
MapInfo.Camera.X1 = 1000
MapInfo.Camera.Z1 = 1000
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -12.2026,
  Y = 0.0078,
  Z = 10.5173,
  Radius = 0.2,
  Action = 1,
  MapType = 9,
  MapNo = 10,
  PosNo = 15
}
local local2 = GetRand(0, 3)
if local2 == 0 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -7.8914,
    Y = 0.0078,
    Z = 11.6147,
    Radius = 0.2,
    Action = 1,
    MapType = 9,
    MapNo = 1,
    PosNo = 6
  }
elseif local2 == 1 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -7.8914,
    Y = 0.0078,
    Z = 11.6147,
    Radius = 0.2,
    Action = 1,
    MapType = 9,
    MapNo = 2,
    PosNo = 7
  }
elseif local2 == 2 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -7.8914,
    Y = 0.0078,
    Z = 11.6147,
    Radius = 0.2,
    Action = 1,
    MapType = 9,
    MapNo = 7,
    PosNo = 12
  }
elseif local2 == 3 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -7.8914,
    Y = 0.0078,
    Z = 11.6147,
    Radius = 0.2,
    Action = 1,
    MapType = 9,
    MapNo = 15,
    PosNo = 20
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 1,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 1,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -12.0361,
  Y = 0.0078,
  Z = 13.181000000000001
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -11,
  Y = 0.0078,
  Z = -8.5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -3.15,
  Y = 0.0078,
  Z = -11
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3.1,
  Y = 0.0078,
  Z = -11
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 12,
  Y = 0.0078,
  Z = -10.5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -10,
  Y = 0.0078,
  Z = -3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -4.6,
  Y = 0.0078,
  Z = -3.2
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 2.8,
  Y = 0.0078,
  Z = -3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 12.6,
  Y = 0.0078,
  Z = -3.5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -12,
  Y = 0.0078,
  Z = 4.5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -4,
  Y = 0.0078,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 2.3,
  Y = 0.0078,
  Z = 5.8
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 11.2,
  Y = 0.0078,
  Z = 3.6
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -11,
  Y = 0.0078,
  Z = 12.5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -5.3,
  Y = 0.0078,
  Z = 10.5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 4,
  Y = 0.0078,
  Z = 13.7
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 11.8,
  Y = 0.0078,
  Z = 10.5
}
MapInfo.PosNum = local1
if CheckGameFlag(1907) == true and CheckGameFlag(1908) == false then
  RegistFieldStartScript("/script/sub00/sub_0008d.lbn")
end
SetFieldBgmNo(5)

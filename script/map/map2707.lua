local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 2
MapInfo.Camera.Z0 = 2.5
MapInfo.Camera.X1 = 6.65
MapInfo.Camera.Z1 = 13
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6.7,
  Y0 = -2,
  Z0 = 8,
  X1 = 6.9,
  Y1 = 2,
  Z1 = 13,
  Action = 0,
  MapType = 27,
  MapNo = 8,
  PosNo = -1
}
if CheckGameFlag(1421) == true and CheckGameFlag(1424) == false and SearchPartyMember(4) == true then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 4.2991,
    Y = 0.0078,
    Z = 4.0975,
    Radius = 1.5,
    Action = 2,
    Script = "/script/sub02/sub_0067g.lbn",
    GameProgL = -1,
    GameProgH = 2000,
    EnableFlag = 1421,
    DisableFlag = 1424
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
  X = -9.7918,
  Y = 0.0078,
  Z = 0
}
MapInfo.PosNum = local1
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(133) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2707.lbn",
    X = 4.9985,
    Y = 0.5078,
    Z = 5.1462
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 5,
  Y = 0.5078,
  Z = 6
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 3.9,
  Y = 0.5078,
  Z = 9.5
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 9}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 51}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
SetFieldBgmNo(8)

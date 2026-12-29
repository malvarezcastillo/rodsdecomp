local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 10
MapInfo.Camera.Z0 = -9.8
MapInfo.Camera.X1 = 20
MapInfo.Camera.Z1 = 2.1
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 10,
  Y0 = -2,
  Z0 = -9.7,
  X1 = 20,
  Y1 = 2,
  Z1 = -9.9,
  Action = 0,
  MapType = 29,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 10,
  Y0 = -2,
  Z0 = 2.2,
  X1 = 20,
  Y1 = 2,
  Z1 = 2.4,
  Action = 0,
  MapType = 29,
  MapNo = 10,
  PosNo = -1
}
if CheckGameFlag(538) == true then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 16.5469,
    Y = 0.0078,
    Z = -6.4409,
    Radius = 2,
    Action = 2,
    Script = "/script/sub00/sub_0019g.lbn",
    GameProgL = 600,
    GameProgH = 2000,
    EnableFlag = 538,
    DisableFlag = 539
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 14,
  Y = 0,
  Z = -7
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
  X = -13.87,
  Y = 0.0078,
  Z = -12.94
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(155) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2906.lbn",
    X = 17.1093,
    Y = 0.0078,
    Z = -1.7624
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 14.1111,
  Y = 0.0078,
  Z = -7.2468
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 17.3799,
  Y = 0.0078,
  Z = -5.0881
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 12.3994,
  Y = 0.0078,
  Z = 0.2349
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 14}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 24}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 8
SetFieldBgmNo(4)

local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 5.55
MapInfo.Camera.Z0 = -1000
MapInfo.Camera.X1 = 9
MapInfo.Camera.Z1 = 1000
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5.5,
  Y0 = -2,
  Z0 = -6,
  X1 = 5.3,
  Y1 = 2,
  Z1 = -4,
  Action = 0,
  MapType = 20,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5.5,
  Y0 = -2,
  Z0 = 2,
  X1 = 5.3,
  Y1 = 2,
  Z1 = 4,
  Action = 0,
  MapType = 20,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 8,
  Y = 0.0205,
  Z = -8.4,
  Radius = 0.4,
  Action = 1,
  MapType = 19,
  MapNo = 4,
  PosNo = 1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 8.0374,
  Y = 0.25,
  Z = 6.94
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 8.0374,
  Y = 0.25,
  Z = 6.94
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -3.8000000000000003,
  Y = 0.0078,
  Z = 10.4
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(137) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2000.lbn",
    X = 6.4407,
    Y = 0.0286,
    Z = -8.5603
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 8.0435,
  Y = 0.0286,
  Z = -6
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.0435,
  Y = 0.0286,
  Z = -3
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.0435,
  Y = 0.0286,
  Z = 0
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.0435,
  Y = 0.0286,
  Z = 3
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 6.4456,
  Y = 0.0286,
  Z = -3
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 6.4456,
  Y = 0.0286,
  Z = -1.5
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 6.4456,
  Y = 0.0286,
  Z = 0
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 60}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 31}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 9}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 8
SetFieldBgmNo(4)

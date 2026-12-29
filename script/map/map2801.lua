local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -10.1
MapInfo.Camera.Z0 = -20
MapInfo.Camera.X1 = 0.1
MapInfo.Camera.Z1 = -4.4
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -10.2,
  Y0 = -2,
  Z0 = -20,
  X1 = -10.4,
  Y1 = 2,
  Z1 = -10,
  Action = 0,
  MapType = 28,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0.2,
  Y0 = -2,
  Z0 = -10,
  X1 = 0.4,
  Y1 = 2,
  Z1 = -5,
  Action = 0,
  MapType = 28,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -7,
  Y0 = -2,
  Z0 = -4.3,
  X1 = -2,
  Y1 = 2,
  Z1 = -4.1,
  Action = 0,
  MapType = 28,
  MapNo = 5,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -5,
  Y = 0,
  Z = -9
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
if CheckGameFlag(190) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2801.lbn",
    X = -3.5,
    Y = 0.0078,
    Z = -17
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -6.9458,
  Y = 0.0078,
  Z = -13.1196
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -4.8779,
  Y = 0.0078,
  Z = -14.5295
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -4.5959,
  Y = 0.0078,
  Z = -12.6497
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -6.0059,
  Y = 0.0078,
  Z = -10.9578
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -6.0059,
  Y = 0.0078,
  Z = -7.949999999999999
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -2.0581,
  Y = 0.0078,
  Z = -7.198
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 12}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 13}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 8
SetFieldBgmNo(4)

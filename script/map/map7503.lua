local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 2.85
MapInfo.Camera.Z0 = -15.2
MapInfo.Camera.X1 = 9.2
MapInfo.Camera.Z1 = -8.85
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 2.8,
  Y0 = -2,
  Z0 = -15,
  X1 = 2.6,
  Y1 = 2,
  Z1 = -12,
  Action = 0,
  MapType = 75,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3,
  Y0 = -2,
  Z0 = -8.8,
  X1 = 9,
  Y1 = 2,
  Z1 = -8.6,
  Action = 0,
  MapType = 75,
  MapNo = 7,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0,
  Z = -2
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0,
  Z = 2
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -13.091099999999999,
  Y = 0.0078,
  Z = 15.3026
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 2,
  Y = 0,
  Z = 0
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(175) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre7503.lbn",
    X = 5.2642,
    Y = 0.0078,
    Z = -11.501
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 5.49,
  Y = 0.0078,
  Z = -14.14
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 7.5,
  Y = 0.0078,
  Z = -13.5
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 7.63,
  Y = 0.0078,
  Z = -11.79
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 22}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 16}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
SetFieldBgmNo(7)

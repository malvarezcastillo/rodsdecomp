local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -7.05
MapInfo.Camera.Z0 = -1
MapInfo.Camera.X1 = 0.05
MapInfo.Camera.Z1 = -1000
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0.1,
  Y0 = -2,
  Z0 = -5.3,
  X1 = 0.3,
  Y1 = 2,
  Z1 = -4.3,
  Action = 0,
  MapType = 27,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0.1,
  Y0 = -2,
  Z0 = -10,
  X1 = 0.3,
  Y1 = 2,
  Z1 = -9,
  Action = 0,
  MapType = 27,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -7.1,
  Y0 = -2,
  Z0 = -10,
  X1 = -7.3,
  Y1 = 2,
  Z1 = -11,
  Action = 0,
  MapType = 27,
  MapNo = 0,
  PosNo = -1
}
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
local1 = 0
if CheckGameFlag(131) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2701.lbn",
    X = -3.7444,
    Y = 0.0078,
    Z = -8.0769
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -6.29,
  Y = 0.0078,
  Z = -7.39
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -4.87,
  Y = 0.0078,
  Z = -5.4
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -4.2,
  Y = 0.0078,
  Z = -3.6
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -2.6,
  Y = 0.0078,
  Z = -3.6
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 31}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 51}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 9}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 10
SetFieldBgmNo(8)

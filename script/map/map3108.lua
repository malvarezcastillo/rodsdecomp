local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 3.95
MapInfo.Camera.Z0 = 3.8
MapInfo.Camera.X1 = 12
MapInfo.Camera.Z1 = 10
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 7,
  Y0 = -2,
  Z0 = 3.9,
  X1 = 9,
  Y1 = 4,
  Z1 = 3.6999999999999997,
  Action = 0,
  MapType = 31,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3.9,
  Y0 = -2,
  Z0 = 5,
  X1 = 3.6999999999999997,
  Y1 = 4,
  Z1 = 7,
  Action = 0,
  MapType = 31,
  MapNo = 7,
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
  X = -13.091099999999999,
  Y = 0.0078,
  Z = 15.3026
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(186) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre3108.lbn",
    X = 4.9958,
    Y = 0.0078,
    Z = 5.27392
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 10.3403,
  Y = 0.0078,
  Z = 4.88061
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.04785,
  Y = 0.0078,
  Z = 5.64086
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 50}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 48}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 10
SetFieldBgmNo(7)

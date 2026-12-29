Fadeout(true, true, 0, 30)
WaitFade()
MultiLotin()
if GetMultiDungeonEnd() == 0 then
  EnterMultiDungeon()
  Fadein(true, true, 30)
  WaitFade()
elseif GetMultiDungeonEnd() == 1 then
  EnterMultiDungeon()
  Fadein(true, true, 30)
  WaitFade()
elseif GetMultiDungeonEnd() == 2 then
  ResetMultiDungeonParam()
  SetUnitPos(-1, 0, 0, 0)
  ChangeMap(74, 0, -1)
  Fadein(true, true, 30)
  WaitFade()
end

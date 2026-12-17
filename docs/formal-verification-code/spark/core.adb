package body Core
  with SPARK_Mode
is

   function Audit_Warn (Present : Citation_Array) return Boolean is
      Warn : Boolean := False;
   begin
      for I in Citation_Index loop
         pragma Loop_Invariant
           (Warn =
              (for some J in Citation_Index =>
                 J < I and then not Present (J)));
         if not Present (I) then
            Warn := True;
         end if;
      end loop;
      return Warn;
   end Audit_Warn;

   function Same_Id (A, B : Integer) return Boolean is (A = B);

   procedure Same_Id_Equivalence (A, B, C : Integer) is
   begin
      null;
   end Same_Id_Equivalence;

   function Resolve_Pin (P : Pin) return Integer is
     (Integer (P) * 7919 + 13);

   procedure Resolve_Pin_Deterministic (P1, P2 : Pin) is
   begin
      null;
   end Resolve_Pin_Deterministic;

   function Compliant (R : Sophaxis_Record) return Boolean is
     (((not R.Published)
       or else (R.Doi and R.Orcid and R.Moderated))
      and then not R.Retained);

   procedure Sophaxis_Rule (R : Sophaxis_Record) is
   begin
      null;
   end Sophaxis_Rule;

   function Ledger_Ok (E : Ledger_Entry) return Boolean is
     ((not E.Standing) or else E.Has_Refutation_Procedure);

   procedure Ledger_Rule (E : Ledger_Entry) is
   begin
      null;
   end Ledger_Rule;

end Core;
